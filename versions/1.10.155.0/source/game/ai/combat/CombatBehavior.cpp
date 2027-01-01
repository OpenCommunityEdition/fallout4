#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x1410bef50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410bef60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bef60

// @f4 0x1410befa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410befb0 {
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
}   // namespace f4m_1410befb0

// @f4 0x1410beff0
// CombatBehavior::CheckTargetChanged   combatbehavior.cpp:21
namespace f4m_1410bf000 {
struct TargetState_1410bf000
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	int m_unk68;
	int m_changedA;  // 6C
	int m_changedB;  // 70
};

struct TargetHub_1410bf000
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	void* m_unk60;
	TargetState_1410bf000* m_state;  // 68
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;

	void* m_unk000;
	void* m_unk008;
	void* m_unk010;
	void* m_unk018;
	void* m_unk020;
	void* m_unk028;
	void* m_unk030;
	void* m_unk038;
	void* m_unk040;
	void* m_unk048;
	void* m_unk050;
	void* m_unk058;
	void* m_unk060;
	void* m_unk068;
	void* m_unk070;
	void* m_unk078;
	void* m_unk080;
	void* m_unk088;
	void* m_unk090;
	void* m_unk098;
	void* m_unk0A0;
	void* m_unk0A8;
	void* m_unk0B0;
	void* m_unk0B8;
	void* m_unk0C0;
	void* m_unk0C8;
	void* m_unk0D0;
	void* m_unk0D8;
	void* m_unk0E0;
	void* m_unk0E8;
	void* m_unk0F0;
	void* m_unk0F8;
	void* m_unk100;
	void* m_unk108;
	void* m_unk110;
	void* m_unk118;
	void* m_unk120;
	void* m_unk128;
	void* m_unk130;
	void* m_unk138;
	void* m_unk140;
	int m_unk148;
	int m_mode;  // 14C
	void* m_unk150;
	TargetHub_1410bf000* m_hub;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorAccessors
{
};

class CombatBehavior : public CombatBehaviorAccessors
{
protected:
	bool CheckTargetChanged();
};

// src: PC_PDB_2019 0x1410bf000
bool CombatBehavior::CheckTargetChanged()
{
	if (CombatBehaviorController_pCurrentThread->m_mode == 1 && !CombatBehaviorController_pCurrentThread->GetInitialUpdate()) {
		TargetState_1410bf000* state = CombatBehaviorController_pCurrentThread->m_hub->m_state;
		return state->m_changedA != state->m_changedB ? true : false;
	}
	return false;
}
}   // namespace f4m_1410bf000

// @f4 0x1410bf060
// CombatBehavior::CreateChildThread   combatbehavior.cpp:34
namespace f4m_1410bf070 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void CombatBehaviorController_AddThread(int64_t a1,uint64_t a2);
uint64_t * CombatBehaviorThread_ctor(uint64_t *a1,int64_t a2,uint64_t a3);
void CombatBehaviorThread_Descend(int64_t a1,uint64_t a2);
uint64_t MemoryManager_Allocate(uint64_t, int, int, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);

int64_t CombatBehavior_CreateChildThread(uint64_t a1,uint32_t a2,char a3)
{
  int64_t l1;
  int64_t l2;
  
  l2 = *(int64_t *)(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(&DAT_1438cc980),(uint64_t)(&DAT_1438cce00));
  }
  l1 = MemoryManager_Allocate((uint64_t)(&DAT_1438cc980),0x198,0,0);
  if (l1 != 0) {
    l2 = (int64_t)(CombatBehaviorThread_ctor((uint64_t *)(l1),*(uint64_t *)(l2 + 0x158),l2));
  } else {
    l2 = 0;
  }
  l1 = *(int64_t *)(*(int64_t *)(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread) + 0x138);
  *(uint32_t *)(l2 + 0x148) = 0;
  CombatBehaviorThread_Descend(l2,*(uint64_t *)(*(int64_t *)(l1 + 0x18) + (uint64_t)a2 * 8));
  *(int64_t *)(l2 + 0x140) = l1;
  if (a3 != '\0') {
    CombatBehaviorController_AddThread(*(uint64_t *)(l2 + 0x158),l2);
  }
  return l2;
}
}   // namespace f4m_1410bf070

// @f4 0x1410bf160
// CombatBehavior::StartChildThread   combatbehavior.cpp:49
namespace f4m_1410bf170 {
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Descend(uint64_t, uint64_t);
void CombatBehaviorController_AddThread(uint64_t, uint64_t);

void CombatBehavior_StartChildThread(uint64_t argument1,int64_t argument2,uint32_t argument3,char argument4)

{
  int64_t value1;
  value1 = *(int64_t *)
           (CombatBehaviorController_pCurrentThread + 0x138);
  *(uint32_t *)(argument2 + 0x148) = 0;
  CombatBehaviorThread_Descend((uint64_t)(argument2),(uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x18) + (uint64_t)argument3 * 8)))
  ;
  *(int64_t *)(argument2 + 0x140) = value1;
  if (argument4 != '\0') {
    CombatBehaviorController_AddThread((uint64_t)(*(uint64_t *)(argument2 + 0x158)),(uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1410bf170

// @f4 0x1410bf1f0
// CombatBehaviorNode::Validate   combatbehavior.cpp:81
namespace f4m_1410bf200 {
struct Self1410bf200 {
    void* f00; void* f08; void* f10; void* f18;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x20 is non-zero
bool CombatBehaviorNode_Validate(Self1410bf200* self)
{
    return self->value > 0;
}
}   // namespace f4m_1410bf200

// @f4 0x1410bf200
// CombatBehaviorBranch::Validate   combatbehavior.cpp:93
namespace f4m_1410bf210 {
// CombatBehaviorBranch_Validate: true if the dword at 0x20 of self equals 1.
// src: reasoned â€” cmp immediate + sete bool test (Q4).
bool CombatBehaviorBranch_Validate(void* self) { return *(int*)((char*)self + 0x20) == 1; }
}   // namespace f4m_1410bf210

// @f4 0x1410bf210
// CombatBehaviorAction::Validate   combatbehavior.cpp:105
namespace f4m_1410bf220 {
// src: reasoned - negated dword field test at 0x20
bool CombatBehaviorAction_Validate(void* self)
{
    return !(*(int*)((char*)self + 0x20));
}
}   // namespace f4m_1410bf220

// @f4 0x1410bf220
// <lambda_adf0a9144d7ebf1f55af4d1113fe5e9d>::<lambda_adf0a9144d7ebf1f55af4d1113fe5e9d>   bsqueuedresourcecollection.h:216
namespace f4m_1410bf230 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_adf0a914_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410bf230

// @f4 0x1410bf230
// <lambda_adf0a9144d7ebf1f55af4d1113fe5e9d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410bf240 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_adf0a914_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bf240

// @f4 0x1410bf2b0
// <lambda_64543b268555977398afd862bb9a1cef>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410bf2c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_64543b26_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410bf2c0

// @f4 0x1410bf340
// <lambda_7fa4746fc894ef0a8b64a6cfb92d99ff>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410bf350 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7fa4746f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410bf350

// @f4 0x1410bf360
// <lambda_7fa4746fc894ef0a8b64a6cfb92d99ff>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410bf370 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_7fa4746f(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410bf370

// @f4 0x1410bf3b0
// <lambda_7603570135b0409b918b0c11a72562ab>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410bf3c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_76035701_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410bf3c0

// @f4 0x1410bf400
// <lambda_7603570135b0409b918b0c11a72562ab>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410bf410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_76035701(ManagedObject* const& object)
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
}   // namespace f4m_1410bf410

// @f4 0x142abb800
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abb810 {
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
}   // namespace f4m_142abb810

// @f4 0x142abb830
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abb840 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abb840

// @f4 0x142abb840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abb850 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abb850

// @f4 0x142abb850
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abb860 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abb860

// @f4 0x142abb860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abb870 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abb870

// @f4 0x142abb870
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abb880 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abb880

// @f4 0x142abb890
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abb8a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abb8a0

// @f4 0x142abb8b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abb8c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abb8c0

// @f4 0x142abb8c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abb8d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abb8d0

// @f4 0x142abb8e0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abb8f0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abb8f0

// @f4 0x142abb900
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abb910 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abb910

// @f4 0x142abb920
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abb930 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abb930

// @f4 0x142abb940
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abb950 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8854;
extern float DAT_145ad8858;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8854 = fBS2HkScaleSC_f;
	DAT_145ad8858 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abb950

// @f4 0x142abb970
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abb980 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8844;
extern float DAT_145ad8848;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8844 = fHk2BSScaleSC;
	DAT_145ad8848 = fHk2BSScaleSC;
}
}   // namespace f4m_142abb980

// @f4 0x142beb2a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb2b0 {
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
}   // namespace f4m_142beb2b0

// @f4 0x142beb300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb310

// @f4 0x142beb310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb320

// @f4 0x142beb320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb330
