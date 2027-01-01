#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include <cstring>

// @f4 0x14016c120
// BGSAnimSoundStateManager::KillSDM   bgsanimaudiostatemanager.cpp:242
namespace f4m_14016c130 {
extern "C" void BSSpinLock_Lock(long*, int);
extern "C" void BSTScatterTableBase_KillTable(uint8_t*, uint8_t*, int);

extern "C" long DAT_1458d4428;
extern "C" long DAT_1458d442c;
extern "C" uint8_t DAT_1436d7f98[];

void BGSAnimSoundStateManager_KillSDM()
{
    BSSpinLock_Lock(&DAT_1458d4428, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    BSTScatterTableBase_KillTable(DAT_1436d7f98, storagePtr, 0);
    long count = DAT_1458d442c;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d4428 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458d442c, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458d442c);
    }
}
}   // namespace f4m_14016c130

// @f4 0x14016c180
// BGSAnimSoundStateManager::Update   bgsanimaudiostatemanager.cpp:248
namespace f4m_14016c190 {
extern bool DAT_1436d7f98[];
extern "C" void BSTScatterTableBase_ConditionalRemoveImpl(__int64, __int64);

__forceinline void Help_1(__int64& v1001, __int64& v1002)
{
    __int64 v_lh0;
    v1001 = ((__int64)&v_lh0);
    v1002 = (__int64)((__int64)DAT_1436d7f98);
}

void BGSAnimSoundStateManager_Update(void)
{
    __int64 v1001;
    __int64 v1002;
    Help_1(v1001, v1002);
    BSTScatterTableBase_ConditionalRemoveImpl((__int64)(v1002), (__int64)(v1001));
    return;
}
}   // namespace f4m_14016c190

// @f4 0x14016c1a0
// BGSAnimSoundStateManager::Revert   bgsanimaudiostatemanager.cpp:256
namespace f4m_14016c1b0 {
extern "C" void BSSpinLock_Lock(long*, int);
extern "C" void BSTScatterTableBase_KillTable(uint8_t*, uint8_t*, int);

extern "C" long DAT_1458d4428;
extern "C" long DAT_1458d442c;
extern "C" uint8_t DAT_1436d7f98[];

void BGSAnimSoundStateManager_Revert()
{
    BSSpinLock_Lock(&DAT_1458d4428, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    BSTScatterTableBase_KillTable(DAT_1436d7f98, storagePtr, 0);
    long count = DAT_1458d442c;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d4428 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458d442c, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458d442c);
    }
}
}   // namespace f4m_14016c1b0

// @f4 0x14016ca50
// BGSAnimSoundStateManager::StartSavedSound   bgsanimaudiostatemanager.cpp:370
namespace f4m_14016ca60 {
struct Actor;
struct SceneObject;
struct ActorActionContext;
struct Form;

struct FixedString
{
    const char* text;
};

struct ActorDispatch
{
    void (*otherOperations[140])();
    SceneObject* (*getModel)(Actor* actor);
};

struct Actor
{
    const ActorDispatch* dispatch;
};

extern Actor* TESObjectREFR_pPlayerRefr;
Form* BGSAudio_GetSoundDescriptor(uint32_t formId);
uint32_t BSFixedString_QLength(const FixedString* text);
SceneObject* BSUtilities_GetObjectByName(SceneObject* root, const FixedString* name,
                           bool includeRoot, bool searchChildren);
void PlayAnimSound(Actor* actor, ActorActionContext* context, const FixedString* name,
                   SceneObject* model, Form* form, bool isPlayer);

void BGSAnimSoundStateManager_StartSavedSound(Actor* actor, ActorActionContext* context, const FixedString* name, uint32_t formId)
{
    Form* form = BGSAudio_GetSoundDescriptor(formId);
    SceneObject* model = actor->dispatch->getModel(actor);
    if (BSFixedString_QLength(name) && model)
    {
        model = BSUtilities_GetObjectByName(model, name, true, true);
    }
    if (form && model)
    {
        PlayAnimSound(actor, context, name, model, form, actor == TESObjectREFR_pPlayerRefr);
    }
}
}   // namespace f4m_14016ca60

// @f4 0x14016cb60
// BGSAnimSoundStateManager::IsAnimSoundTag   bgsanimaudiostatemanager.cpp:424
namespace f4m_14016cb70 {
extern "C" uint64_t ReleaseAllTagC_f;
extern "C" uint64_t PlayTagC_f;
extern "C" uint64_t PlayAtTagC_f;
extern "C" uint64_t StopTagC_f;
extern "C" uint64_t ReleaseTagC_f;

extern "C" uint8_t BGSAnimSoundStateManager_IsAnimSoundTag(uint64_t* self, uint32_t flag)
{
    uint64_t value = *self;
    uint8_t isDefault = (value == ReleaseAllTagC_f);
    if (isDefault != 0 || flag == 0) {
        return isDefault;
    }
    if (value == PlayTagC_f || value == PlayAtTagC_f || value == StopTagC_f || value == ReleaseTagC_f) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14016cb70

// @f4 0x14016cc10
// <lambda_788da6c5ea08fe4d0b93c55262e44eaf>::operator()   bgsanimaudiostatemanager.cpp:64
namespace f4m_14016cc20 {
struct Context;
struct Arg;

// src: reasoned name
struct Part {
    char unknown000[1];
};

// An item with a part at +0x04.  src: reasoned name
struct Item {
    uint32_t unknown000;
    Part part;
};

void BSSoundHandle_Release(Part* part, bool value);

// Turns the item's part on; always continues.
int lambda_788da6c5_op_call(Context* context, Arg* arg, Item** slot)
{
    BSSoundHandle_Release(&(*slot)->part, true);
    return 1;
}
}   // namespace f4m_14016cc20

// @f4 0x14016cc40
// <lambda_788da6c5ea08fe4d0b93c55262e44eaf>::<helper_func_cdecl>   bgsanimaudiostatemanager.cpp:64
namespace f4m_14016cc50 {
struct Context;

// src: reasoned name
struct Part {
    char unknown000[1];
};

// An item with a part at +0x04.  src: reasoned name
struct Item {
    uint32_t unknown000;
    Part part;
};

void BSSoundHandle_Release(Part* part, bool value);

// Turns the item's part on; always continues.
int lambda_788da6c5(Context* context, Item** slot)
{
    BSSoundHandle_Release(&(*slot)->part, true);
    return 1;
}
}   // namespace f4m_14016cc50

// @f4 0x14016d1e0
// <lambda_0761635c854b0bda2f30403de9e3d05c>::<helper_func_cdecl>   bgsanimaudiostatemanager.cpp:176
namespace f4m_14016d1f0 {
extern "C" void lambda_0761635c_op_call(uint32_t param_rcx, uint32_t* param_rdx, void* param_r8, void* param_r9);

void lambda_0761635c(void* param_rcx, void* param_rdx, void* param_r8)
{
    uint32_t param_rcx_val = *(uint32_t*)param_rcx;
    void* param_r9_val = param_r8;
    uint32_t out_val = param_rcx_val;

    lambda_0761635c_op_call(0, &out_val, param_rdx, param_r9_val);
}
}   // namespace f4m_14016d1f0

// @f4 0x14016d3d0
// `anonymous namespace'::StopAllAnimSounds   bgsanimaudiostatemanager.cpp:181
namespace f4m_14016d3e0 {
extern "C" void BSSpinLock_Lock(long*, int);
extern "C" void BSTScatterTableBase_KillTable(uint8_t*, uint8_t*, int);

extern "C" long DAT_1458d4428;
extern "C" long DAT_1458d442c;
extern "C" uint8_t DAT_1436d7f98[];

void StopAllAnimSounds_f()
{
    BSSpinLock_Lock(&DAT_1458d4428, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    BSTScatterTableBase_KillTable(DAT_1436d7f98, storagePtr, 0);
    long count = DAT_1458d442c;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d4428 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458d442c, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458d442c);
    }
}
}   // namespace f4m_14016d3e0

// @f4 0x14016d430
// <lambda_ec90030dacedbc4fe8a819204a6dbaca>::operator()   bgsanimaudiostatemanager.cpp:184
namespace f4m_14016d440 {
extern "C" {
    void RefAnimSounds_StopAllSounds(void* param);
}

int32_t lambda_ec90030d_op_call(void* param_rdi, void* param_rsi, void** param_r8)
{
    RefAnimSounds_StopAllSounds(*param_r8);
    return 1;
}
}   // namespace f4m_14016d440

// @f4 0x14016d450
// <lambda_ec90030dacedbc4fe8a819204a6dbaca>::<helper_func_cdecl>   bgsanimaudiostatemanager.cpp:187
namespace f4m_14016d460 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void RefAnimSounds_StopAllSounds(unsigned __int64);

unsigned int lambda_ec90030d(void*, Arg1* apArg1)
{
	RefAnimSounds_StopAllSounds(apArg1->u0);
	return 1;
}
}   // namespace f4m_14016d460

// @f4 0x14016d5f0
// <lambda_d652fd5619b9efd0316ce2beacfaacce>::operator()   bgsanimaudiostatemanager.cpp:204
namespace f4m_14016d600 {
class SearchTarget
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
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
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
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void* Find(void* a_key);  // 2E8
};

// src: reasoned - search functor: stores the first non-null Find(key) result and stops there.
struct FindFirstFunctor
{
	uint32_t lambda_d652fd56_op_call(SearchTarget* const& a_target);

	void** result;  // 00
	void*  key;     // 08
};

uint32_t FindFirstFunctor::lambda_d652fd56_op_call(SearchTarget* const& a_target)
{
	*result = a_target->Find(key);
	return *result == 0;
}
}   // namespace f4m_14016d600

// @f4 0x14016d920
// <lambda_28440554331903b995756a2352c1c322>::operator()   aiprocess.h:1453
namespace f4m_14016d930 {
// The provider's virtual table block; slot 0x2e8 resolves a stored value.
// src: reasoned name
struct ProviderVTable {
    void* unknown[0x5d];
    void* (*Resolve)(void* self, void* argument);  // 0x2e8
};

// A provider object: its table pointer.
// src: reasoned name
struct Provider {
    ProviderVTable* vtable;  // 0x00
};

// The link target: the slot written by the resolve and the argument handed to it.
// src: reasoned name
struct LinkTarget {
    void** slot;      // 0x00
    void* argument;   // 0x08
};

// Resolves a value through the provider and stores it in the target slot.
// Tells whether the slot ended up empty.
// src: reasoned name
bool Link_Resolve(LinkTarget** self, Provider** source)
{
    LinkTarget* target = *self;
    Provider* provider = *source;
    *target->slot = provider->vtable->Resolve(provider, target->argument);
    return *target->slot == NULL;
}
}   // namespace f4m_14016d930

// @f4 0x14016d9e0
// <lambda_e7548c45444b6c3f7bea67e8b7c867eb>::operator()   aiprocess.h:1441
namespace f4m_14016d9f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int lambda_e7548c45_op_call(uint64_t *argument1,int64_t *argument2)
{
  uint64_t *value1;
  uint64_t value2;

  argument2 = (int64_t *)*argument2;
  if (*(char *)((int64_t)argument2 + 0x1a) == *(char *)*argument1) {
    value1 = *(uint64_t **)argument1[1];
    value2 = ((Callback2R)(*(uint64_t *)(*argument2 + 0x2e8)))((uint64_t)(argument2), (uint64_t)(value1[1]));
    *(uint64_t *)*value1 = value2;
    return *(int64_t *)*value1 == 0;
  }
  return true;
}
}   // namespace f4m_14016d9f0

// @f4 0x14016dee0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1181
namespace f4m_14016def0 {
extern "C" {
uint32_t __fastcall lambda_0d39bfce_op_call(void* visitor, void* key, void* val, bool* outErase);
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
void* __fastcall BSFixedString_op_assign(void* dst, const void* src);
void* __fastcall BSTSmartPointer_op_assign_2(void* dst, const void* src);
void __fastcall BSTScatterTableEntry_dtor_2(void* obj);
}

struct IterEntry {
    uint64_t key;
    uint64_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x14016def0
    void VisitAndPrune(void* visitor);
};
void IterTable::VisitAndPrune(void* visitor) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    uint32_t st = 1;
    while (cur != end2) {
        if (st != 1) {
            break;
        }
        bool doErase = false;
        st = lambda_0d39bfce_op_call(visitor, &cur->key, &cur->val, &doErase);
        if (doErase) {
            if (cur) {
                IterEntry* next = cur->next;
                if (next) {
                    IterEntry* toFree;
                    if (next == sentinel) {
                        uint32_t h;
                        BSCRC32_GenerateCRC(&h, cur->key, 0);
                        IterEntry* bucket = &entries[h & (capacity - 1)];
                        if (bucket != cur) {
                            while (bucket->next != cur) { bucket = bucket->next; }
                            bucket->next = sentinel;
                        }
                        toFree = cur;
                        ++cur;
                    } else {
                        BSFixedString_op_assign(&cur->key, &next->key);
                        BSTSmartPointer_op_assign_2(&cur->val, &next->val);
                        cur->next = next->next;
                        if (next < cur) { ++cur; }
                        toFree = next;
                    }
                    BSTScatterTableEntry_dtor_2(toFree);
                    ++freeCount;
                }
                bool go2 = true;
                while (go2) {
                    if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
                }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_14016def0

// @f4 0x14016e090
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_e7548c45444b6c3f7bea67e8b7c867eb> >   bstarray.h:712
namespace f4m_14016e0a0 {
struct Obj_14016e0a0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void* Resolve(void* arg);
    char pad[0x1a - 8];
    uint8_t kind;           // 0x1a
};

struct Slot_14016e0a0
{
    void** out;             // 0x00
    void* arg;              // 0x08
};

struct Query_14016e0a0
{
    uint8_t* kind;          // 0x00
    Slot_14016e0a0** slot;  // 0x08
};

struct Entry_14016e0a0
{
    Obj_14016e0a0* obj;     // 0x00
    char pad08[0x20];
};

struct Array_14016e0a0
{
    Entry_14016e0a0* data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    Entry_14016e0a0* begin() { return size == 0 ? 0 : data; }
    Entry_14016e0a0* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach(Query_14016e0a0* query);
};

int Array_14016e0a0::BSTArray_ForEach(Query_14016e0a0* query)
{
    int result = 1;
    Entry_14016e0a0* it = begin();
    Entry_14016e0a0* last = end();
    for (; it != last; ++it)
    {
        Obj_14016e0a0* obj = it->obj;
        if (obj->kind == *query->kind)
        {
            Slot_14016e0a0* slot = *query->slot;
            *slot->out = obj->Resolve(slot->arg);
            result = *slot->out == 0;
        }
        else
            result = 1;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14016e0a0

// @f4 0x14016e150
// AIProcess::ForEachEquippedItem<<lambda_28440554331903b995756a2352c1c322> >   aiprocess.h:1438
namespace f4m_14016e160 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_14016e160

// @f4 0x14016e200
// AIProcess::ForEachEquippedWeapon<<lambda_d652fd5619b9efd0316ce2beacfaacce> >   aiprocess.h:1452
namespace f4m_14016e210 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel14016e210 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach(void*, void**);

int AIProcess_ForEachEquippedWeapon(Rel14016e210* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel14016e210* obj = (Rel14016e210*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_14016e210

// @f4 0x14016e2a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1505
namespace f4m_14016e2b0 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A handle to a playing sound.  src: modding community (Buffout 4 PDB, name)
class BSSoundHandle {
public:
    // BSSoundHandle::Release  // src: modding community (Buffout 4 PDB)
    void BSSoundHandle_Release(bool stop);

    uint32_t soundID;
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace {
// The sound of one animation event.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AnimSoundEntry {
    uint32_t refCount;
    BSSoundHandle sound;
};
}

// A hash table: names to animation sounds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class AnimSoundTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<AnimSoundEntry> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_788da6c5ea08fe4d0b93c55262e44eaf_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_788da6c5ea08fe4d0b93c55262e44eaf_: releases each sound (its type has no name in C++).
struct ReleaseSounds788da6c5 {
    BSContainer::ForEachResult operator()(BSFixedString& name, BSTSmartPointer<AnimSoundEntry>& entry)
    {
        entry->sound.BSSoundHandle_Release(true);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void AnimSoundTable::BSTScatterTableBase_ForEachImpl<ReleaseSounds788da6c5>(ReleaseSounds788da6c5& functor)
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
}   // namespace f4m_14016e2b0

// @f4 0x14016e660
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:962
namespace f4m_14016e670 {
// src: reasoned name from the reference count released by the table.
struct ReferencedFormTable;

// src: reasoned names from the occupied slots and their chain links.
struct FormTableEntry;

struct FormTableSlot {
    ReferencedFormTable* table;
    FormTableEntry* next;
};

struct FormTableEntry {
    uint32_t formID;
    FormTableSlot slot;
};

// src: reasoned names from the slot walk and the free-slot bookkeeping.
struct FormTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormTableEntry* endOfChain;
    void* allocationContext;
    FormTableEntry* entries;
};

// src: reasoned names from the nested cleanup and atomic reference release.
struct ReferencedFormTable {
    uintptr_t owner;
    FormTable table;
    long refCount;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern char BSTScatterTableKernel_NoOpFunctor;

void RefAnimSounds_StopAllSounds(ReferencedFormTable* table);
void BSTScatterTableBase_KillTable_2(FormTable* table, const void* endOfChain, bool releaseStorage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// src: reasoned name from clearing occupied slots and optionally freeing their storage.
void ClearFormTable(FormTable* table, const void* endOfChain, bool releaseStorage)
{
    FormTableEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                FormTableSlot& slot = entry->slot;
                if (slot.next) {
                    RefAnimSounds_StopAllSounds(slot.table);
                    ReferencedFormTable* referencedTable = slot.table;
                    slot.next = nullptr;
                    if (referencedTable && _InterlockedDecrement(&referencedTable->refCount) == 0) {
                        BSTScatterTableBase_KillTable_2(&referencedTable->table, &BSTScatterTableKernel_NoOpFunctor, true);
                        if (DAT_1438cce00 != 2) {
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        DAT_1438cc980.Deallocate(referencedTable, false);
                    }
                }
                ++entry;
            } while (remaining);
        }

        if (releaseStorage) {
            FormTableEntry* entries = table->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(entries, false);
            table->capacity = 0;
            table->entries = nullptr;
        }
    } else {
        table->capacity = 0;
    }

    table->freeIndex = table->freeCount = table->capacity;
}
}   // namespace f4m_14016e670

// @f4 0x14016e910
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:438
namespace f4m_14016e920 {
struct FixedStr_14016e920;
extern "C" void BSFixedString_ctor(FixedStr_14016e920* dst, const FixedStr_14016e920* src);

struct FixedStr_14016e920 {
    void* pData;
    __forceinline FixedStr_14016e920(const FixedStr_14016e920& o) { BSFixedString_ctor(this, &o); }
};

struct RefObj_14016e920 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSFixedString_dtor(uint64_t* m);
}

struct SmartPtr_14016e920 {
    RefObj_14016e920* ptr;

    __forceinline SmartPtr_14016e920& operator=(const SmartPtr_14016e920& other) {
        RefObj_14016e920* old = ptr;
        RefObj_14016e920* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(&old->member10);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_14016e920(const SmartPtr_14016e920& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_14016e920;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14016e920* dst, ScatterEntry_14016e920* next, const FixedStr_14016e920* key, const SmartPtr_14016e920* value);

struct ScatterEntry_14016e920 {
    FixedStr_14016e920 key;
    SmartPtr_14016e920 value;
    ScatterEntry_14016e920* next;

    __forceinline ScatterEntry_14016e920(ScatterEntry_14016e920* nextEntry, const FixedStr_14016e920& newKey, const SmartPtr_14016e920& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14016e920;
extern ScatterEntry_14016e920* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14016e920* table, ScatterEntry_14016e920* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14016e920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14016e920* sentinel;
    bool SetAt(ScatterEntry_14016e920* entries, uint32_t hash, const FixedStr_14016e920* key, const SmartPtr_14016e920* value);
};

// src: PC_PDB_2019 0x14016e920
bool ScatterTable_14016e920::SetAt(ScatterEntry_14016e920* entries, uint32_t hash, const FixedStr_14016e920* key, const SmartPtr_14016e920* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14016e920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14016e920(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14016e920* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14016e920* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14016e920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14016e920), entry, sizeof(ScatterEntry_14016e920));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14016e920

// @f4 0x1401710b0
// `anonymous namespace'::RefAnimSounds::StopAllSounds   bgsanimaudiostatemanager.cpp:62
namespace f4m_1401710c0 {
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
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

class BSSoundHandle
{
public:
    bool Release(bool abImmediate);
    unsigned int uiSoundID;
    bool bAssumeSuccess;
    unsigned int eState;
};

// The game's RefAnimSounds is in an anonymous namespace, which cannot be named in a matching symbol.
namespace AnimAudio
{
    // src: reasoned names (a sound handle after a 4-byte id)
    struct AnimSound
    {
        unsigned int uiEventID;
        BSSoundHandle kHandle;
    };

    class RefAnimSounds
    {
    public:
        // RefAnimSounds::StopAllSounds
        void RefAnimSounds_StopAllSounds();

        BSTHashMap<unsigned int, AnimSound*, BSTDefaultScatterTable> kSounds;
    };

    // src: PC_PDB_2019 0x1401710c0
    void RefAnimSounds::RefAnimSounds_StopAllSounds()
    {
        for (BSTHashMap<unsigned int, AnimSound*, BSTDefaultScatterTable>::const_iterator it = kSounds.begin(), itEnd = kSounds.end(); it != itEnd; ++it)
            it->kValue->kHandle.Release(true);
    }
}
}   // namespace f4m_1401710c0

// @f4 0x1429ad110
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ad120 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ad120

// @f4 0x1429ad160
// `anonymous namespace'::`dynamic initializer for 'AnimSoundLock''   bgsanimaudiostatemanager.cpp:73
namespace f4m_1429ad170 {
extern uint32_t DAT_1458d442c;

void init_AnimSoundLock()
{
    DAT_1458d442c = 0;
}
}   // namespace f4m_1429ad170

// @f4 0x1429ad170
// `anonymous namespace'::`dynamic initializer for 'AnimSoundMap''   bgsanimaudiostatemanager.cpp:72
namespace f4m_1429ad180 {
void destroy_AnimSoundMap();
void atexit_f(void (*callback)());

void init_AnimSoundMap() { atexit_f(destroy_AnimSoundMap); }
}   // namespace f4m_1429ad180

// @f4 0x1429ad1d0
// `anonymous namespace'::`dynamic initializer for 'PlayAtTagC''   bgsanimaudiostatemanager.cpp:76
namespace f4m_1429ad1e0 {
struct BSFixedString;
extern BSFixedString PlayAtTagC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_PlayAtTagC();
int atexit_f(void (*function)());

// Builds the global "SoundPlayAt" string and schedules its release.  src: STRING "SoundPlayAt"
int init_PlayAtTagC()
{
    BSFixedString_ctor_2(&PlayAtTagC_f, "SoundPlayAt");
    return atexit_f(destroy_PlayAtTagC);
}
}   // namespace f4m_1429ad1e0

// @f4 0x1429ad200
// `anonymous namespace'::`dynamic initializer for 'PlayTagC''   bgsanimaudiostatemanager.cpp:75
namespace f4m_1429ad210 {
struct BSFixedString;
extern BSFixedString PlayTagC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_PlayTagC();
int atexit_f(void (*function)());

// Builds the global "SoundPlay" string and schedules its release.  src: STRING "SoundPlay"
int init_PlayTagC()
{
    BSFixedString_ctor_2(&PlayTagC_f, "SoundPlay");
    return atexit_f(destroy_PlayTagC);
}
}   // namespace f4m_1429ad210

// @f4 0x1429ad230
// `anonymous namespace'::`dynamic initializer for 'ReleaseAllTagC''   bgsanimaudiostatemanager.cpp:79
namespace f4m_1429ad240 {
struct BSFixedString;
extern BSFixedString ReleaseAllTagC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_ReleaseAllTagC();
int atexit_f(void (*function)());

// Builds the global "SoundAnimationEnd" string and schedules its release.  src: STRING "SoundAnimationEnd"
int init_ReleaseAllTagC()
{
    BSFixedString_ctor_2(&ReleaseAllTagC_f, "SoundAnimationEnd");
    return atexit_f(destroy_ReleaseAllTagC);
}
}   // namespace f4m_1429ad240

// @f4 0x1429ad260
// `anonymous namespace'::`dynamic initializer for 'ReleaseTagC''   bgsanimaudiostatemanager.cpp:78
namespace f4m_1429ad270 {
struct BSFixedString;
extern BSFixedString ReleaseTagC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_ReleaseTagC();
int atexit_f(void (*function)());

// Builds the global "SoundRelease" string and schedules its release.  src: STRING "SoundRelease"
int init_ReleaseTagC()
{
    BSFixedString_ctor_2(&ReleaseTagC_f, "SoundRelease");
    return atexit_f(destroy_ReleaseTagC);
}
}   // namespace f4m_1429ad270

// @f4 0x1429ad290
// `anonymous namespace'::`dynamic initializer for 'StopTagC''   bgsanimaudiostatemanager.cpp:77
namespace f4m_1429ad2a0 {
struct BSFixedString;
extern BSFixedString StopTagC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_StopTagC();
int atexit_f(void (*function)());

// Builds the global "SoundStop" string and schedules its release.  src: STRING "SoundStop"
int init_StopTagC()
{
    BSFixedString_ctor_2(&StopTagC_f, "SoundStop");
    return atexit_f(destroy_StopTagC);
}
}   // namespace f4m_1429ad2a0

// @f4 0x142b58650
// `anonymous namespace'::`dynamic atexit destructor for 'AnimSoundMap''
namespace f4m_142b58660 {
extern unsigned char DAT_1436d7f98[];
void BSTScatterTableBase_KillTable_3(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor_3();

void destroy_AnimSoundMap()
{
    BSTScatterTableBase_KillTable_3(DAT_1436d7f98, BSTScatterTableKernel_NoOpFunctor_3, 1);
    BSTScatterTableKernel_dtor(DAT_1436d7f98);
}
}   // namespace f4m_142b58660

// @f4 0x142b58680
// `anonymous namespace'::`dynamic atexit destructor for 'PlayAtTagC''
namespace f4m_142b58690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayAtTagC_f;
void BSFixedString_dtor(void *object);

void destroy_PlayAtTagC() { BSFixedString_dtor(&PlayAtTagC_f); }
}   // namespace f4m_142b58690

// @f4 0x142b58690
// `anonymous namespace'::`dynamic atexit destructor for 'PlayTagC''
namespace f4m_142b586a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayTagC_f;
void BSFixedString_dtor(void *object);

void destroy_PlayTagC() { BSFixedString_dtor(&PlayTagC_f); }
}   // namespace f4m_142b586a0

// @f4 0x142b586a0
// `anonymous namespace'::`dynamic atexit destructor for 'ReleaseAllTagC''
namespace f4m_142b586b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReleaseAllTagC_f;
void BSFixedString_dtor(void *object);

void destroy_ReleaseAllTagC() { BSFixedString_dtor(&ReleaseAllTagC_f); }
}   // namespace f4m_142b586b0

// @f4 0x142b586b0
// `anonymous namespace'::`dynamic atexit destructor for 'ReleaseTagC''
namespace f4m_142b586c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReleaseTagC_f;
void BSFixedString_dtor(void *object);

void destroy_ReleaseTagC() { BSFixedString_dtor(&ReleaseTagC_f); }
}   // namespace f4m_142b586c0

// @f4 0x142b586c0
// `anonymous namespace'::`dynamic atexit destructor for 'StopTagC''
namespace f4m_142b586d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StopTagC_f;
void BSFixedString_dtor(void *object);

void destroy_StopTagC() { BSFixedString_dtor(&StopTagC_f); }
}   // namespace f4m_142b586d0
