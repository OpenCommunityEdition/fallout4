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

// @f4 0x14016c080
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016c090 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016c090

// @f4 0x14016c0d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016c0e0 {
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
}   // namespace f4m_14016c0e0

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

// @f4 0x14016cb10
// BGSAnimSoundStateManager::QPlayTag   bgsanimaudiostatemanager.cpp:386
namespace f4m_14016cb20 {
// src: reasoned name

extern unsigned char PlayTagC_f[];

void* BGSAnimSoundStateManager_QPlayTag()
{
    return PlayTagC_f;
}
}   // namespace f4m_14016cb20

// @f4 0x14016cb20
// BGSAnimSoundStateManager::QPlayAtTag   bgsanimaudiostatemanager.cpp:393
namespace f4m_14016cb30 {
// src: reasoned name

extern unsigned char PlayAtTagC_f[];

void* BGSAnimSoundStateManager_QPlayAtTag()
{
    return PlayAtTagC_f;
}
}   // namespace f4m_14016cb30

// @f4 0x14016cb30
// BGSAnimSoundStateManager::QStopTag   bgsanimaudiostatemanager.cpp:400
namespace f4m_14016cb40 {
// src: reasoned name

extern unsigned char StopTagC_f[];

void* BGSAnimSoundStateManager_QStopTag()
{
    return StopTagC_f;
}
}   // namespace f4m_14016cb40

// @f4 0x14016cb40
// BGSAnimSoundStateManager::QReleaseTag   bgsanimaudiostatemanager.cpp:407
namespace f4m_14016cb50 {
struct SharedState;
extern SharedState ReleaseTagC_f;

SharedState* BGSAnimSoundStateManager_QReleaseTag()
{
    return &ReleaseTagC_f;
}
}   // namespace f4m_14016cb50

// @f4 0x14016cb50
// BGSAnimSoundStateManager::QReleaseAllTag   bgsanimaudiostatemanager.cpp:414
namespace f4m_14016cb60 {
// src: reasoned name

extern unsigned char ReleaseAllTagC_f[];

void* BGSAnimSoundStateManager_QReleaseAllTag()
{
    return ReleaseAllTagC_f;
}
}   // namespace f4m_14016cb60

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

// @f4 0x14016cbb0
// <lambda_4b15148eea68aa92b2fc5a62e967c8bf>::<lambda_4b15148eea68aa92b2fc5a62e967c8bf>   aiprocess.h:1380
namespace f4m_14016cbc0 {
void* lambda_4b15148e_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14016cbc0

// @f4 0x14016cbc0
// <lambda_4b15148eea68aa92b2fc5a62e967c8bf>::operator()   aiprocess.h:1380
namespace f4m_14016cbd0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4b15148e_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14016cbd0

// @f4 0x14016cbf0
// <lambda_faef6b0bed7930b5a55295396a2df397>::operator()   aiprocess.h:1395
namespace f4m_14016cc00 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_faef6b0b_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14016cc00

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

// @f4 0x14016d640
// <lambda_88db3036276c38868819a32d217853fd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016d650 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_88db3036_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016d650

// @f4 0x14016d6c0
// <lambda_572cdcc0751d86c2b4f08c6b68235efd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016d6d0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_572cdcc0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016d6d0

// @f4 0x14016d750
// <lambda_89bfad0e99f59f6ed6af8b476652ef57>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016d760 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_89bfad0e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14016d760

// @f4 0x14016d770
// <lambda_89bfad0e99f59f6ed6af8b476652ef57>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14016d780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_89bfad0e(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14016d780

// @f4 0x14016d7c0
// <lambda_c112a383cee9856f0dc1a5028fbb6844>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016d7d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c112a383_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14016d7d0

// @f4 0x14016d810
// <lambda_c112a383cee9856f0dc1a5028fbb6844>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14016d820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c112a383(ManagedObject* const& object)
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
}   // namespace f4m_14016d820

// @f4 0x14016d8b0
// <lambda_886cb0b61ec34a883c0144b3b764bc60>::operator()   aiprocess.h:1441
namespace f4m_14016d8c0 {
class TESForm;
class FormEntryArray;

struct FormEntry14016d8c0 {
    TESForm* form;
};

struct FormTypeCollector14016d8c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14016d8c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14016d8c0(FormTypeCollector14016d8c0* collector, const FormEntry14016d8c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14016d8c0

// @f4 0x14016d8f0
// <lambda_5d31bbd07102fbd959f09e383ac04ba8>::operator()   aiprocess.h:1453
namespace f4m_14016d900 {
void BSTArray_Add_2(void* apArg1);

int lambda_5d31bbd0_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14016d900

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

// @f4 0x14016d980
// <lambda_41f871382aca54b6fe6d38333490375d>::operator()   aiprocess.h:1441
namespace f4m_14016d990 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_41f87138_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14016d990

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

// @f4 0x14016da80
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:606
namespace f4m_14016da90 {
extern "C" {
    void __fastcall BSTSmartPointer_op_assign(void* dst, const void* src);
    void __fastcall BSTScatterTableEntry_dtor(void* entry);
}

struct RmEntry_14016da90 {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    RmEntry_14016da90* next;
};

struct OutFunctor_14016da90 {
    uint64_t* outVal;
};

struct RmTable_14016da90 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_14016da90* sentinel;

    // Removes a matching key from the scatter table, copies out its value, and destroys the entry.
    // src: PC_PDB_2019 0x14016da90
    bool ConditionalRemoveAt(RmEntry_14016da90* entries, uint32_t hash, const uint32_t& key, OutFunctor_14016da90& out);
};

bool RmTable_14016da90::ConditionalRemoveAt(RmEntry_14016da90* entries, uint32_t hash, const uint32_t& key, OutFunctor_14016da90& out) {
    bool removed = false;
    if (entries) {
        RmEntry_14016da90* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_14016da90* prev = 0;
            do {
                if (cur->key == k) {
                    BSTSmartPointer_op_assign(out.outVal, &cur->val);
                    RmEntry_14016da90* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        BSTScatterTableEntry_dtor(cur);
                    } else {
                        BSTScatterTableEntry_dtor(cur);
                        memcpy_s(cur, sizeof(RmEntry_14016da90), next, sizeof(RmEntry_14016da90));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14016da90

// @f4 0x14016db90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:606
namespace f4m_14016dba0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

inline void HeapFree(void* a_ptr)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(a_ptr, false);
}

// Reference-counted object holding a name; freed through the memory manager when the last reference goes.
struct NamedRefObject
{
    static void operator delete(void* a_ptr) { HeapFree(a_ptr); }

    void IncRef() { _InterlockedIncrement(&refCount); }

    long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    BSFixedString name;
};

struct NamedRefPtr
{
    NamedRefPtr& operator=(const NamedRefPtr& a_rhs)
    {
        NamedRefObject* incoming = a_rhs.ptr;
        NamedRefObject* old = ptr;
        if (incoming != old) {
            if (incoming) {
                incoming->IncRef();
            }
            ptr = incoming;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    NamedRefObject* ptr;
};

// One slot of a scatter table keyed by BSFixedString.
struct NamedRefEntry
{
    BSFixedString key;
    NamedRefPtr value;
    NamedRefEntry* next;
};

void BSTScatterTableEntry_dtor_2(NamedRefEntry* a_entry);

struct NamedRefTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    NamedRefEntry* sentinel;
};

// Copies the removed value out of the table.
struct NamedRefCopyFunctor
{
    NamedRefPtr* result;

    void operator()(const NamedRefPtr& a_value) const
    {
        *result = a_value;
    }
};

// Removes the entry with the given key from its bucket chain, handing its value to the functor first.
bool BSTScatterTableKernel_ConditionalRemoveAt(NamedRefTable* a_this, NamedRefEntry* a_entries, uint32_t a_hash, const BSFixedString* a_key, NamedRefCopyFunctor* a_functor)
{
    bool result = false;
    if (a_entries) {
        NamedRefEntry* entry = &a_entries[a_hash & (a_this->capacity - 1)];
        if (entry->next) {
            NamedRefEntry* prev = 0;
            do {
                if (entry->key.data == a_key->data) {
                    (*a_functor)(entry->value);
                    NamedRefEntry* next = entry->next;
                    result = true;
                    if (next == a_this->sentinel) {
                        if (prev) {
                            prev->next = a_this->sentinel;
                        }
                        BSTScatterTableEntry_dtor_2(entry);
                    } else {
                        BSTScatterTableEntry_dtor_2(entry);
                        memcpy_s(entry, sizeof(NamedRefEntry), next, sizeof(NamedRefEntry));
                        next->next = 0;
                    }
                    ++a_this->free;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!result && entry != a_this->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14016dba0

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

// @f4 0x14016e340
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:342
namespace f4m_14016e350 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_op_assign_2(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_op_assign_2(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14016e350

// @f4 0x14016e3b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:342
namespace f4m_14016e3c0 {
struct SharedResource;

struct ResourcePointer
{
    SharedResource* resource;
};

struct ResourceEntry
{
    uint32_t key;
    ResourcePointer value;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t reserved00;
    uint32_t capacity;
    uint64_t reserved08;
    ResourceEntry* endOfChain;
};

ResourcePointer& BSTSmartPointer_op_assign(ResourcePointer* destination, const ResourcePointer& source);

inline ResourceEntry* FindResource(const ResourceTable* table, ResourceEntry* buckets,
                                   uint32_t hash, const uint32_t* key)
{
    ResourceEntry* found = 0;
    if (buckets)
    {
        ResourceEntry* entry = &buckets[(table->capacity - 1) & hash];
        if (entry && entry->next)
        {
            const uint32_t lookupKey = *key;
            do
            {
                if (entry->key == lookupKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != table->endOfChain);
        }
    }
    return found;
}

bool BSTScatterTableKernel_GetAt_2(const ResourceTable* table, ResourceEntry* buckets, uint32_t hash,
                  const uint32_t* key, ResourcePointer* output)
{
    ResourceEntry* entry = FindResource(table, buckets, hash, key);
    const bool found = entry != 0;
    if (found)
    {
        BSTSmartPointer_op_assign(output, entry->value);
    }
    return found;
}
}   // namespace f4m_14016e3c0

// @f4 0x14016e420
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:962
namespace f4m_14016e430 {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern char BSTScatterTableKernel_NoOpFunctor[];   // inner table functor: void(const BSFixedString&, const BSTSmartPointer<AnimSoundEntry>&)
void BSTScatterTableBase_KillTable_2(void* apTable, void* apFunctor, bool abFreeMemory);   // inner BSTScatterTableBase<BSFixedString, AnimSoundEntry...>::KillTable

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle { public: uint32_t iHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
};
class TESObjectREFR;

struct BSTSmartPointerIntrusiveRefCount {
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* p) {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->~T();
            GetMemoryManager().Deallocate(p, false);
        }
    }
    T* pObject;
};

namespace {
class RefAnimSounds {
public:
    ~RefAnimSounds() { BSTScatterTableBase_KillTable_2(&kSounds, BSTScatterTableKernel_NoOpFunctor, true); }
    uint64_t unk00;
    char kSounds[0x28];          // 08 BSTHashMap<BSFixedString, BSTSmartPointer<AnimSoundEntry>>
    volatile long uiRefCount;    // 30
};
}

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> RefAnimSoundsPtr;

template <class K, class V>
struct BSTScatterTableDefaultKVStorage {
    K GetKey() const { return key; }
    K key;     // 00
    V value;   // 08
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;   // 10
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E, uint32_t N> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class H, class A>
struct BSTScatterTableTraits {
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType EntryType;
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory);
    uint32_t unk00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const EntryType* pSentinel;   // 10
    uint64_t unk18;
    EntryType* pEntries;    // 20
};

typedef BSTScatterTableTraits<RefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefHandle>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage>, 8> > RefAnimSoundsTraits;
typedef void RefAnimSoundsFunctor(const RefHandle&, const RefAnimSoundsPtr&);

// src: PC_PDB_2019 0x14016e430
template <>
template <>
void BSTScatterTableBase<RefAnimSoundsTraits>::KillTable<RefAnimSoundsFunctor>(RefAnimSoundsFunctor& aFunctor, bool abFreeMemory) {
    if (pEntries) {
        EntryType* pEntry = pEntries;
        uint32_t uiCount = uiCapacity;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->GetKey(), pEntry->value);
                RefAnimSounds* pSounds = pEntry->value.pObject;
                pEntry->pNext = 0;
                RefAnimSoundsPtr::Release(pSounds);
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            void* pMemory = pEntries;
            GetMemoryManager().Deallocate(pMemory, false);
            uiCapacity = 0;
            pEntries = 0;
        }
    } else {
        uiCapacity = 0;
    }
    uiFree = uiCapacity;
    uiFreeIndex = uiCapacity;
}
}   // namespace f4m_14016e430

// @f4 0x14016e540
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:962
namespace f4m_14016e550 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016e550 {
    volatile long refCount;
};

struct Cls_14016e550 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_14016e550 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_2(Cls_14016e550* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry_14016e550* entry = static_cast<Entry_14016e550*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    RefCounted_14016e550* rbx = static_cast<RefCounted_14016e550*>(entry->unk08);
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&rbx->refCount) == 0) {
                            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
                            if (DAT_1438cce00 != 2) {
                                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
                        }
                    }
                    BSFixedString_dtor(entry);
                }
                entry = reinterpret_cast<Entry_14016e550*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_14016e550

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

// @f4 0x14016e780
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:438
namespace f4m_14016e790 {
struct RefObj_14016e790 {
    uint64_t unk00[6];
    volatile long refCount;
};

struct SmartPtr_14016e790;
extern "C" {
void BSTSmartPointer_op_assign(SmartPtr_14016e790* dst, const SmartPtr_14016e790* src);
}

struct SmartPtr_14016e790 {
    RefObj_14016e790* ptr;

    SmartPtr_14016e790(const SmartPtr_14016e790& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_14016e790 {
    uint32_t key;
    SmartPtr_14016e790 value;
    ScatterEntry_14016e790* next;
    ScatterEntry_14016e790(const uint32_t& newKey, const SmartPtr_14016e790& newValue, ScatterEntry_14016e790* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14016e790;
extern ScatterEntry_14016e790* BSTScatterTableKernel_GetNewEntry(ScatterTable_14016e790* table, ScatterEntry_14016e790* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_14016e790 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14016e790* sentinel;
    bool SetAt(ScatterEntry_14016e790* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14016e790* value);
};

// src: PC_PDB_2019 0x14016e790
bool ScatterTable_14016e790::SetAt(ScatterEntry_14016e790* entries, uint32_t hash, const uint32_t* key, const SmartPtr_14016e790* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14016e790* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14016e790(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14016e790* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_op_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14016e790* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_14016e790* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14016e790(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14016e790), entry, sizeof(ScatterEntry_14016e790));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14016e790(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14016e790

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

// @f4 0x14016eae0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:1058
namespace f4m_14016eaf0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14016eaf0

// @f4 0x14016eb70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1058
namespace f4m_14016eb80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14016eb80

// @f4 0x14016eed0
// BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>::BSAutoLock<BSSpinLock,BSAutoLockDefaultPolicy>   bsautolock.h:104
namespace f4m_14016eee0 {
uint64_t BSSpinLock_Lock(uint64_t, uint32_t);

uint64_t BSAutoLock_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    BSSpinLock_Lock(arg2, 0);
    return arg1;
}
}   // namespace f4m_14016eee0

// @f4 0x14016f070
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`   bstscattertable.h:1611
namespace f4m_14016f080 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_14016f080

// @f4 0x14016f0d0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BSTSmart   bstscattertable.h:70
namespace f4m_14016f0e0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* BSTScatterTableEntry_ctor(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    BSFixedString_ctor(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_14016f0e0

// @f4 0x14016f200
// `anonymous namespace'::AnimSoundEntry::AnimSoundEntry   bgsanimaudiostatemanager.cpp:51
namespace f4m_14016f210 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();
    void* pData;
};

class BGSSoundDescriptorForm;

class BSSoundHandle
{
public:
    BSSoundHandle() throw() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

struct AnimSoundEntry_14016f210
{
    AnimSoundEntry_14016f210(const BGSSoundDescriptorForm* apSound, float aMaxDistSq, const BSFixedString& arNodeName, bool aActive, bool aIsLoop) throw();

    uint32_t uiCount;
    BSSoundHandle hSound;
    BSFixedString sNodeName;
    const BGSSoundDescriptorForm* pSound;
    float fMaxDistSq;
    bool bActive;
    bool bIsLoop;
};

// src: PC_PDB_2019 0x14016f210 (`anonymous namespace'::AnimSoundEntry::AnimSoundEntry)
AnimSoundEntry_14016f210::AnimSoundEntry_14016f210(const BGSSoundDescriptorForm* apSound, float aMaxDistSq, const BSFixedString& arNodeName, bool aActive, bool aIsLoop) throw()
    : uiCount(0), sNodeName(arNodeName), pSound(apSound), fMaxDistSq(aMaxDistSq), bActive(aActive), bIsLoop(aIsLoop)
{
}
}   // namespace f4m_14016f210

// @f4 0x14016f310
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount> >::~AsKeyStorage<BSPointe   handletypes.h:126
namespace f4m_14016f320 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14016f320 {
    uint8_t unk00[8];
    void* ptr08;
};

struct Node_14016f320 {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void HandleDetail_AsKeyStorage_dtor(Cls_14016f320* self)
{
    Node_14016f320* node = static_cast<Node_14016f320*>(self->ptr08);
    if (node != nullptr) {
        if (_InterlockedDecrement(&node->refCount30) == 0) {
            BSTScatterTableBase_KillTable_2(node->unk08, &BSTScatterTableKernel_NoOpFunctor, true);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14016f320

// @f4 0x14016f470
// BSTScatterTableDefaultKVStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableD   handletypes.h:144
namespace f4m_14016f480 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14016f320 {
    uint8_t unk00[8];
    void* ptr08;
};

struct Node_14016f320 {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor(Cls_14016f320* self)
{
    Node_14016f320* node = static_cast<Node_14016f320*>(self->ptr08);
    if (node != nullptr) {
        if (_InterlockedDecrement(&node->refCount30) == 0) {
            BSTScatterTableBase_KillTable_2(node->unk08, &BSTScatterTableKernel_NoOpFunctor, true);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_14016f480

// @f4 0x14016f4e0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<
namespace f4m_14016f4f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableDefaultKVStorage_dtor_2(void** self) {
    long* ref = static_cast<long*>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(ref) == 0) {
        BSFixedString_dtor(reinterpret_cast<uint8_t*>(ref) + 0x10);
        HeapFree(ref);
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_14016f4f0

// @f4 0x14016f550
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:73
namespace f4m_14016f560 {
struct MemoryManager;
struct BucketEntry;
struct BucketValue;

struct BucketTable
{
    uint32_t entryCount;
    uint32_t bucketCount;
    void* allocator;
    BucketEntry* freeEntries;
    BucketEntry* endEntries;
    BucketEntry* entries;
};

struct SharedTable
{
    void* allocator;
    BucketTable table;
    long references;
};

struct TableHandle
{
    void* allocator;
    SharedTable* shared;
    BucketEntry* current;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor_2(BucketEntry* entry, BucketValue* value);
void BSTScatterTableBase_KillTable_2(BucketTable* table, void (*destroy)(BucketEntry*, BucketValue*), bool freeEntries);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableEntry_dtor(TableHandle* handle)
{
    SharedTable* shared = handle->shared;
    handle->current = 0;

    if (shared && _InterlockedDecrement(&shared->references) == 0)
    {
        BSTScatterTableBase_KillTable_2(&shared->table, BSTScatterTableKernel_NoOpFunctor_2, true);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Deallocate(&DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14016f560

// @f4 0x14016f5c0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmar   bstscattertable.h:73
namespace f4m_14016f5d0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14016f5d0 {
    uint8_t unk00[8];
    void* unk08;
    uint64_t unk10;
};

struct RefCounted_14016f5d0 {
    volatile long refCount;
};

extern "C" void BSTScatterTableEntry_dtor_2(Cls_14016f5d0* self)
{
    RefCounted_14016f5d0* rbx = static_cast<RefCounted_14016f5d0*>(self->unk08);
    self->unk10 = 0;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 0x10);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace f4m_14016f5d0

// @f4 0x14016f650
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:753
namespace f4m_14016f660 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor()
{
}
}   // namespace f4m_14016f660

// @f4 0x14016f660
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:753
namespace f4m_14016f670 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_2()
{
}
}   // namespace f4m_14016f670

// @f4 0x14016f670
// BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14016f680 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f680 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTSmartPointer_dtor(RefCounted_14016f680** self)
{
    RefCounted_14016f680* obj = *self;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14016f680

// @f4 0x14016f6d0
// BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_14016f6e0 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* param, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f6e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
    uint32_t unk34;
};

extern "C" void BSTSmartPointer_dtor_2(void** self)
{
    RefCounted_14016f6e0* obj = static_cast<RefCounted_14016f6e0*>(*self);
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(obj) + 8, &BSTScatterTableKernel_NoOpFunctor, 1);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_14016f6e0

// @f4 0x14016f7a0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage   bstscattertable.h:75
namespace f4m_14016f7b0 {
void BSTSmartPointer_op_assign(uint32_t*, uint32_t*);

void* BSTScatterTableEntry_op_assign(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    BSTSmartPointer_op_assign((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_14016f7b0

// @f4 0x14016f7e0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_14016f7f0 {
extern "C" void BSFixedString_op_assign(void* self);
extern "C" void BSTSmartPointer_op_assign_2(void* self, void* other);

extern "C" void* BSTScatterTableEntry_op_assign_2(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    BSFixedString_op_assign(self);
    BSTSmartPointer_op_assign_2(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace f4m_14016f7f0

// @f4 0x14016f820
// BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14016f830 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f830 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted_14016f830** BSTSmartPointer_op_assign_2(RefCounted_14016f830** self, RefCounted_14016f830** src)
{
    RefCounted_14016f830* incoming = *src;
    RefCounted_14016f830* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(current) + 0x10);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, current, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14016f830

// @f4 0x14016f8a0
// BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14016f8b0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f8b0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted_14016f8b0* BSTSmartPointer_op_assign_3(RefCounted_14016f8b0** self, RefCounted_14016f8b0* ptr)
{
    RefCounted_14016f8b0* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (DAT_1438cce00 != 2) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return reinterpret_cast<RefCounted_14016f8b0*>(self);
}
}   // namespace f4m_14016f8b0

// @f4 0x14016f910
// BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14016f920 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* BSTScatterTableKernel_NoOpFunctor;

struct RefCounted_14016f920 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_14016f920 {
    void* ptr;
};

extern "C" Cls_14016f920* BSTSmartPointer_op_assign(Cls_14016f920* self, void** other)
{
    void* rax = *other;
    void* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14016f920*>(rax)->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14016f920*>(rdi)->refCount) == 0) {
                BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(rdi) + 8, &BSTScatterTableKernel_NoOpFunctor, true);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14016f920

// @f4 0x14016f990
// BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14016f9a0 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* a, bool b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* BSTScatterTableKernel_NoOpFunctor;

struct RefCounted_14016f9a0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_14016f9a0 {
    RefCounted_14016f9a0* ptr;
};

extern "C" Cls_14016f9a0* BSTSmartPointer_op_assign_4(Cls_14016f9a0* self, RefCounted_14016f9a0* other)
{
    RefCounted_14016f9a0* old = self->ptr;
    if (other != old) {
        if (other != nullptr) {
            _InterlockedIncrement(&other->refCount);
        }
        self->ptr = other;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_KillTable_2(reinterpret_cast<uint8_t*>(old) + 8, &BSTScatterTableKernel_NoOpFunctor, true);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_14016f9a0

// @f4 0x14016fb50
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:137
namespace f4m_14016fb60 {
void BSTSmartPointer_op_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_op_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14016fb60

// @f4 0x14016fb70
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:137
namespace f4m_14016fb80 {
void BSTSmartPointer_op_assign_2(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmartPointer_op_assign_2(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_14016fb80

// @f4 0x14016fb90
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage
namespace f4m_14016fba0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableEntry_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTScatterTableEntry_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14016fba0

// @f4 0x14016fbf0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14016fc00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableEntry_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTScatterTableEntry_scalar_deleting_destructor_2(void* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor_2(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14016fc00

// @f4 0x14016fc50
// `anonymous namespace'::AnimSoundEntry::`scalar deleting destructor'
namespace f4m_14016fc60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* AnimSoundEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace f4m_14016fc60

// @f4 0x14016fcb0
// `anonymous namespace'::RefAnimSounds::`scalar deleting destructor'
namespace f4m_14016fcc0 {
extern "C" {
void BSTScatterTableBase_KillTable_2(void* p, const void* q, uint8_t flag);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
extern const uint8_t BSTScatterTableKernel_NoOpFunctor[];
}

void* RefAnimSounds_scalar_deleting_destructor(void* self, uint32_t flags)
{
    BSTScatterTableBase_KillTable_2(static_cast<uint8_t*>(self) + 8, BSTScatterTableKernel_NoOpFunctor, 1);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14016fcc0

// @f4 0x14016fd40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1665
namespace f4m_14016fd50 {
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

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_14016fd50

// @f4 0x14016fd90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14016fda0 {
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

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_14016fda0

// @f4 0x14016ff40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BS   bstscattertable.h:1666
namespace f4m_14016ff50 {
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
}   // namespace f4m_14016ff50

// @f4 0x14016ff80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14016ff90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14016ff90

// @f4 0x140170090
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:301
namespace f4m_1401700a0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_1401700a0

// @f4 0x1401700f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:301
namespace f4m_140170100 {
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

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140170100

// @f4 0x140170150
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:1133
namespace f4m_140170160 {
// Looks up a key in a scatter table keyed by 32-bit values and copies its value out; false when the key is absent.

typedef unsigned int uint32_t;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

// The 8-byte value type (a private stand-in); BSTSmartPointer_op_assign copies one into another.
struct Value
{
    unsigned char unknown000[8];
};
void BSTSmartPointer_op_assign(Value& target, const Value& source);

// BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        unsigned char unknown004[4];
        Value value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint32_t& key, Value& value);

    unsigned char unknown000[4];
    uint32_t capacity;
    unsigned char unknown008[8];
    Entry* sentinel;
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint32_t& key, Value& value)
{
    uint32_t hash = HashKey(key);
    Entry* found = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign(value, found->value);
    return result;
}
}   // namespace f4m_140170160

// @f4 0x1401701f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1133
namespace f4m_140170200 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_op_assign_2(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_2(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_op_assign_2(destination, &found->value);
    return result;
}
}   // namespace f4m_140170200

// @f4 0x140170290
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:236
namespace f4m_1401702a0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_RefAnimSoundsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1401702a0

// @f4 0x1401702f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:236
namespace f4m_140170300 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSTScatterTableKernel_GetNewEntry_2(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_AnimSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_140170300

// @f4 0x140170470
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:148
namespace f4m_140170480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140170480

// @f4 0x140170480
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:148
namespace f4m_140170490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140170490

// @f4 0x140170550
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140170560 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140170560
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140170660
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140170670 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140170670
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140170770
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::AnimSoundEntry>::Release   bstsmartpointer.h:428
namespace f4m_140170780 {
struct SharedPayload
{
    void* data;
};

struct SharedAllocation
{
    long references;
    uint64_t unidentified08;
    SharedPayload payload;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(SharedPayload* payload);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

void BSTSmartPointerIntrusiveRefCount_Release(SharedAllocation* allocation)
{
    if (allocation && _InterlockedDecrement(&allocation->references) == 0)
    {
        BSFixedString_dtor(&allocation->payload);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
    }
}
}   // namespace f4m_140170780

// @f4 0x1401707c0
// BSTSmartPointerIntrusiveRefCount<`anonymous namespace'::RefAnimSounds>::Release   bstsmartpointer.h:428
namespace f4m_1401707d0 {
extern "C" void BSTScatterTableBase_KillTable_2(void* self, void* a, bool flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTScatterTableKernel_NoOpFunctor;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1401707d0 {
    uint8_t unk00[8];
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_2(Cls_1401707d0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        BSTScatterTableBase_KillTable_2(&self->unk08, &BSTScatterTableKernel_NoOpFunctor, true);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_1401707d0

// @f4 0x140170820
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTab   bsthashmap.h:228
namespace f4m_140170830 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct FormScatterTable
{
    void* BSTScatterTableKernel_ConditionalRemoveAt_2(void* entries, uint32_t hash, const uint32_t& key, void** value);
    void* Insert(const uint32_t& key, void* value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        void* item = value;
        return BSTScatterTableKernel_ConditionalRemoveAt_2(entries, hash, key, &item);
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t grow;
    void* sentinel;
    void* unk18;
    void* entries;
};

struct FormScatterMap
{
    void* InsertForm(const uint32_t& key, void* value);

    void* vtable;
    FormScatterTable table;
};

// src: reasoned name (hashes the key and inserts the value into the scatter table)
void* FormScatterMap::InsertForm(const uint32_t& key, void* value)
{
    return table.Insert(key, value);
}
}   // namespace f4m_140170830

// @f4 0x140170880
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<`anonymous na   bsthashmap.h:228
namespace f4m_140170890 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140170890
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140170890
{
	void*           vtbl;   // 00
	Table_140170890 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140170890::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140170890* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140170890

// @f4 0x1401708e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:681
namespace f4m_1401708f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_2(a, b, c, d, &value);
}
}   // namespace f4m_1401708f0

// @f4 0x140170910
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:681
namespace f4m_140170920 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140170920

// @f4 0x140170940
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:1442
namespace f4m_140170950 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void BSTSmartPointer_op_assign(void* destination, const void* source);
extern "C" void BSTScatterTableEntry_dtor(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* BSTScatterTableBase_RemoveAtImpl(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                BSCRC32_GenerateCRC_2(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                BSTSmartPointer_op_assign(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            BSTScatterTableEntry_dtor(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, where->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_140170950

// @f4 0x140170a30
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:1150
namespace f4m_140170a40 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 32-bit id (BSTHashMap-style); only the entry table pointer is named.
struct IdMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, int seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(IdMap* map, MapEntry* entries, uint32_t hash, const uint32_t* key, MapValue** value);

// Inserts value under key: hashes the key, then hands both to the map's insert.
void BSTScatterTableBase_RemoveAtImpl_2(IdMap* map, const uint32_t* key, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    MapValue* entryValue = value;
    BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, key, &entryValue);
}
}   // namespace f4m_140170a40

// @f4 0x140170a90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1442
namespace f4m_140170aa0 {
struct FixedString {
    const char* text;
};

struct EntryValue;
struct EntryReference {
    EntryValue* pointer;
};

struct TableEntry {
    FixedString key;
    EntryReference value;
    TableEntry* next;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uintptr_t value, uint32_t seed);
extern void BSFixedString_op_assign(FixedString* destination, const FixedString* source);
extern void BSTSmartPointer_op_assign_2(EntryReference* destination, const EntryReference* source);
extern void BSTScatterTableEntry_dtor_2(TableEntry* entry);

struct TableIterator {
    TableEntry* current;
    TableEntry* end;

    TableIterator(TableEntry* entry, TableEntry* limit) : current(entry), end(limit) {}

    void SkipEmpty() {
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }
};

struct ResourceTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* endOfChain;
    void* allocator;
    TableEntry* entries;

    TableIterator BSTScatterTableBase_RemoveAtImpl_3(const TableIterator& position);
};

TableIterator ResourceTable::BSTScatterTableBase_RemoveAtImpl_3(const TableIterator& position) {
    TableEntry* current = position.current;
    if (current) {
        TableEntry* removed = current->next;
        if (removed) {
            if (removed == endOfChain) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, reinterpret_cast<uintptr_t>(current->key.text), 0);
                TableEntry* first = entries + ((capacity - 1) & hash);
                if (first != current) {
                    TableEntry* previous = first;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = endOfChain;
                }
                removed = current;
                ++current;
            } else {
                BSFixedString_op_assign(&current->key, &removed->key);
                BSTSmartPointer_op_assign_2(&current->value, &removed->value);
                current->next = removed->next;
                if (removed < current)
                    ++current;
            }
            BSTScatterTableEntry_dtor_2(removed);
            ++freeCount;
        }

        TableIterator next(current, position.end);
        next.SkipEmpty();
        current = next.current;
    }
    return TableIterator(current, position.end);
}
}   // namespace f4m_140170aa0

// @f4 0x140170b90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1150
namespace f4m_140170ba0 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void BSCRC32_GenerateCRC(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* const& value);
    bool BSTScatterTableBase_RemoveAtImpl_4(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::BSTScatterTableBase_RemoveAtImpl_4(const uint64_t& key, MapValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    MapValue* inserted = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, inserted);
}
}   // namespace f4m_140170ba0

// @f4 0x140170c10
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_140170c20 {
extern "C" {
    void BSFixedString_op_assign(void* param);
    void BSTSmartPointer_op_assign_2(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set(void* param, void* param2) {
    BSFixedString_op_assign(param);
    BSTSmartPointer_op_assign_2((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_140170c20

// @f4 0x140170c40
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_140170c50 {
extern "C" {
    void BSFixedString_op_assign(void* param);
    void BSTSmartPointer_op_assign_2(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_2(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    BSFixedString_op_assign(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_op_assign_2(arg_rcx, arg_rdx);
}
}   // namespace f4m_140170c50

// @f4 0x140170c90
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatt   bstscattertable.h:370
namespace f4m_140170ca0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140170ca0

// @f4 0x140170de0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:370
namespace f4m_140170df0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140170df0

// @f4 0x140170f30
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<`anonymous namespace'::RefAnimSounds,BSTSmartPointerIntrusiveRefCount>,BSTScatter   bstscattertable.h:1077
namespace f4m_140170f40 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140170f40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140170f40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140170f40* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140170f40* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140170f40

// @f4 0x140170fc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<`anonymous namespace'::AnimSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1077
namespace f4m_140170fd0 {
struct HashMap_140170fd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140170fd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140170fd0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140170fd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140170fd0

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

// @f4 0x1429ad0e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ad0f0 {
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
}   // namespace f4m_1429ad0f0

// @f4 0x1429ad110
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ad120 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ad120

// @f4 0x1429ad120
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ad130 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ad130

// @f4 0x1429ad130
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ad140 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ad140

// @f4 0x1429ad140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429ad150 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ad150

// @f4 0x1429ad150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ad160 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ad160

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

// @f4 0x1429ad180
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ad190 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429ad190

// @f4 0x1429ad1a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ad1b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ad1b0

// @f4 0x1429ad1c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ad1d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ad1d0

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

// @f4 0x1429ad2c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ad2d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429ad2d0

// @f4 0x1429ad2e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429ad2f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429ad2f0

// @f4 0x1429ad300
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429ad310 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429ad310

// @f4 0x1429ad320
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429ad330 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429ad330

// @f4 0x1429ad340
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429ad350 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429ad350

// @f4 0x1429ad360
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ad370 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4474;
extern "C" float DAT_1458d4478;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4474 = v;
    DAT_1458d4478 = v;
}
}   // namespace f4m_1429ad370

// @f4 0x1429ad390
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ad3a0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4464;
extern "C" float DAT_1458d4468;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4464 = v;
    DAT_1458d4468 = v;
}
}   // namespace f4m_1429ad3a0

// @f4 0x142b585b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b585c0 {
class BSHandleRefObject142b585c0 {
public:
    virtual ~BSHandleRefObject142b585c0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b585c0 {
    BSHandleRefObject142b585c0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b585c0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b585c0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b585c0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b585c0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b585c0

// @f4 0x142b58610
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b58620 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b58620

// @f4 0x142b58620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b58630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b58630

// @f4 0x142b58630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b58640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b58640

// @f4 0x142b58640
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b58650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b58650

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
