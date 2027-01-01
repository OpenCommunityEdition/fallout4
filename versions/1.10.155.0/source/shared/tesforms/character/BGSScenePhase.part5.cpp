#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <memory>
#include <string.h>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x14059ed20
// BGSScenePhase::BGSScenePhase   bgsscenephase.cpp:97
namespace f4m_14059ed30 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// A list of conditions.  src: PC_PDB_2019 0x14059ed30
class TESCondition {
public:
    TESCondition();

    void* head;
};

// A scene phase.  src: PC_PDB_2019 0x14059ed30
class BGSScenePhase {
public:
    BGSScenePhase();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    uint16_t iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ed30
BGSScenePhase::BGSScenePhase()
{
    MemoryContextScope scope(0x1);
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
}   // namespace f4m_14059ed30

// @f4 0x14059ed80
// BGSScenePhase::~BGSScenePhase   bgsscenephase.cpp:115
namespace f4m_14059ed90 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void TESCondition_dtor(Object* obj);

void BGSScenePhase_dtor(Object* obj)
{
    TESCondition_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    TESCondition_dtor(obj);
}
}   // namespace f4m_14059ed90

// @f4 0x14059f760
// BGSScenePhase::LoadGame   bgsscenephase.cpp:416
namespace f4m_14059f770 {
struct Object;

struct Member12_Object
{
	char data[0x1];
};

struct Member13_Object
{
	char data[0x1];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x12];
	Member12_Object k12;
	Member13_Object k13;
	Member14_Object k14;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSScenePhase_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k13, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k12, 1, 1);
}
}   // namespace f4m_14059f770

// @f4 0x14059f870
// BGSScenePhase::Revert   bgsscenephase.cpp:432
namespace f4m_14059f880 {
// Reasoned: clears three state bytes (0x12-0x14).
struct FUN_14059f880_Object
{
    void BGSScenePhase_Revert();

    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

void FUN_14059f880_Object::BGSScenePhase_Revert()
{
    unk13 = 0;
    unk14 = 0;
    unk12 = 0;
}
}   // namespace f4m_14059f880

// @f4 0x1405a06b0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_1405a06c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a06c0

// @f4 0x1405a0720
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::GetNext   tesobjectrefr_events.h:108
namespace f4m_1405a0730 {
struct ObjectWithPointer58 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *pointer58;
};

void *REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(ObjectWithPointer58 *object) { return object->pointer58; }
}   // namespace f4m_1405a0730

// @f4 0x1405a0dd0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::SetNext   tesobjectrefr_events.h:115
namespace f4m_1405a0de0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_1405a0de0
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_1405a0de0* a_previous);
};

struct Owner58_1405a0de0
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_1405a0de0* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Owner58_1405a0de0* a_this, Handler58_1405a0de0* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_1405a0de0
