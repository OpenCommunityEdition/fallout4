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
