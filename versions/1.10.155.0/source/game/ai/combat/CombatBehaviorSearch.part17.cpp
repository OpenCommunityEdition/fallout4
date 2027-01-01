#include "f4_common.h"
#include <stdint.h>
#include "ActorState.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>
#include "NiPointer.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSPathingLocation.h"

// @f4 0x141196230
// CombatBehaviorContextSearch::SetCoverLocation   combatbehaviorsearch.cpp:182
namespace f4m_141196240 {
class CountedObject
{
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&refCount)) DeleteThis(); }

    volatile long refCount;     // 0x08
};

// Stores a counted object in the context of the search behavior.
void CombatBehaviorContextSearch_SetCoverLocation(NiPointer<CountedObject>& target, CountedObject* object)
{
    target = object;
}
}   // namespace f4m_141196240

// @f4 0x141196270
// CombatBehaviorContextSearch::SaveGame   combatbehaviorsearch.cpp:189
namespace f4m_141196280 {
uint64_t CombatStaticBlackboard_SaveGame();
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t BGSWorldLocation_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);
uint64_t AITimeStamp_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorContextSearch_SaveGame(uint64_t arg1, uint64_t arg2)
{
    CombatStaticBlackboard_SaveGame();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
    CombatObjectT_Save(arg2, value261);
    BGSWorldLocation_SaveGame(arg1 + 0x8, arg2);
    AITimer_SaveGame(arg1 + 0x20, arg2);
    AITimeStamp_SaveGame(arg1 + 0x28, arg2);
    const uint32_t value731 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2c);
    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value821 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value761 + 4) <= value821)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value761 + 4));
    }
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value971) + value1001) = value731;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value761 + 4);
    return value1001;
}
}   // namespace f4m_141196280

// @f4 0x141196300
// CombatBehaviorContextSearch::LoadGame   combatbehaviorsearch.cpp:203
namespace f4m_141196310 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two floats read from a source by AITimer_LoadGame (which then adjusts the first when it is out of range).
struct FloatPair
{
	float m_first;   // 0
	float m_second;  // 4
};

// The member at +8, read from a source by BGSWorldLocation_LoadGame (its contents are not used here).
struct LoadedMember08_141196310
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

// The four-byte member at +0x28, read from a source by AITimeStamp_LoadGame (its contents are not used here).
struct LoadedMember28_141196310
{
	unsigned int unk00;  // 00
};

struct LoadedObject_141196310;

NiRefObject* CombatObjectT_Load(void* a_source);
void CombatStaticBlackboard_LoadGame(LoadedObject_141196310* a_object, void* a_source);
void BGSWorldLocation_LoadGame(LoadedMember08_141196310* a_member, void* a_source);
void AITimer_LoadGame(FloatPair* a_pair, void* a_source);
void AITimeStamp_LoadGame(LoadedMember28_141196310* a_member, void* a_source);
void BGSLoadGameBuffer_LoadDataEndian(void* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// An object loaded from a source: a reference-counted pointer at +0, a member at +8, a float pair at +0x20, a member
// at +0x28 and a four-byte value at +0x2c.
struct LoadedObject_141196310
{
	NiPointer<NiRefObject>   m_pointer;   // 00
	LoadedMember08_141196310 m_member08;  // 08
	FloatPair                m_pair;      // 20
	LoadedMember28_141196310 m_member28;  // 28
	unsigned int             m_value;     // 2C

	void CombatBehaviorContextSearch_LoadGame(void* a_source);
};

// Runs CombatStaticBlackboard_LoadGame on the object first, then assigns the pointer from the source (counted assignment written out)
// and reads every other member in order; the last read is the tail call.
void LoadedObject_141196310::CombatBehaviorContextSearch_LoadGame(void* a_source)
{
	CombatStaticBlackboard_LoadGame(this, a_source);
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	BGSWorldLocation_LoadGame(&m_member08, a_source);
	AITimer_LoadGame(&m_pair, a_source);
	AITimeStamp_LoadGame(&m_member28, a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value, 4, 4);
}
}   // namespace f4m_141196310

// @f4 0x141196d00
// CombatBehaviorSearch::SaveGame   combatbehaviorsearch.cpp:463
namespace f4m_141196d10 {
void AITimer_SaveGame(void*, void*);
void CombatObjectT_Save(void*, void*);

void CombatBehaviorSearch_SaveGame(void* apArg1, void* apArg2)
{
    CombatObjectT_Save(apArg2, *reinterpret_cast<void**>(apArg1));
    AITimer_SaveGame(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_141196d10

// @f4 0x141196d40
// CombatBehaviorSearch::LoadGame   combatbehaviorsearch.cpp:473
namespace f4m_141196d50 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by CombatBehaviorSearch_LoadGame.
struct PointerAndMember_141196d50
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorSearch_LoadGame(void* a_source);
};

void PointerAndMember_141196d50::CombatBehaviorSearch_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&m_member, a_source);
}
}   // namespace f4m_141196d50

// @f4 0x1411970b0
// CombatBehaviorSearchWander::Update   combatbehaviorsearch.cpp:606
namespace f4m_1411970c0 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner1411970c0 {
    CombatTask* task;

    void CombatBehaviorSearchWander_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner1411970c0::CombatBehaviorSearchWander_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_1411970c0

// @f4 0x141197160
// CombatBehaviorSearchWander::LoadGame   combatbehaviorsearch.cpp:627
namespace f4m_141197170 {
struct ObjectReader;

struct CombatObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long references;
};

struct CombatObjectReference
{
    CombatObject* object;
};

CombatObject* CombatObjectT_Load(ObjectReader* reader);

void CombatBehaviorSearchWander_LoadGame(CombatObjectReference* reference, ObjectReader* reader)
{
    CombatObject* replacement = CombatObjectT_Load(reader);
    CombatObject* previous = reference->object;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        reference->object = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            return previous->DeleteThis();
    }
}
}   // namespace f4m_141197170

// @f4 0x141198370
// CombatBehaviorSearchLocation::SaveGame   combatbehaviorsearch.cpp:936
namespace f4m_141198380 {
struct Object;
struct Localm18;

struct Member28_Object
{
	char data[0x8];
};

struct Member30_Object
{
	char data[0x30];
};

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
	Member30_Object k30;
	Member60_Object k60;
};

struct Localm18
{
	char pad00[0x10];
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatSearchLocation_SaveGame(void*, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);
void PathingStreamSaveGame_ctor(void*, unsigned __int64);
void BSPathingLocation_Write(void*, void*);
void PathingStreamSaveGame_dtor(void*);

void CombatBehaviorSearchLocation_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatObjectT_Save(auiArg1, apThis->u8);
	CombatObjectT_Save(auiArg1, apThis->u10);
	CombatObjectT_Save(auiArg1, apThis->u18);
	CombatObjectT_Save(auiArg1, apThis->u20);
	CombatSearchLocation_SaveGame(&apThis->k30, auiArg1);
	AITimer_SaveGame(&apThis->k28, auiArg1);
	PathingStreamSaveGame_ctor(&kLocalm18, auiArg1);
	BSPathingLocation_Write(&apThis->k60, &kLocalm18);
	PathingStreamSaveGame_dtor(&kLocalm18);
}
}   // namespace f4m_141198380

// @f4 0x141198860
// CombatBehaviorSearchCenter::Update   combatbehaviorsearch.cpp:1020
namespace f4m_141198870 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner141198870 {
    CombatTask* task;

    void CombatBehaviorSearchCenter_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner141198870::CombatBehaviorSearchCenter_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_141198870

// @f4 0x141198910
// CombatBehaviorSearchCenter::LoadGame   combatbehaviorsearch.cpp:1041
namespace f4m_141198920 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct ObjectHolder
{
    RefCounted* object;
};

RefCounted* CombatObjectT_Load(void* source);

void CombatBehaviorSearchCenter_LoadGame(ObjectHolder* holder, void* source)
{
    RefCounted* newObject = CombatObjectT_Load(source);
    RefCounted* oldObject = holder->object;
    if (oldObject == newObject)
        return;
    if (newObject != NULL)
        _InterlockedIncrement(&newObject->refCount);
    holder->object = newObject;
    if (oldObject != NULL)
    {
        if (_InterlockedDecrement(&oldObject->refCount) == 0)
            oldObject->unknown008();
    }
}
}   // namespace f4m_141198920

// @f4 0x1411990a0
// CombatBehaviorSearchInvestigateDoor::SaveGame   combatbehaviorsearch.cpp:1160
namespace f4m_1411990b0 {
extern "C" void CombatObjectT_Save(void* self, void* arg);
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* out, void* in);
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* arg, uint32_t flags);

struct Cls_1411990b0 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[0x14];
};

struct RefCounted_1411990b0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorSearchInvestigateDoor_SaveGame(Cls_1411990b0* self, void* arg)
{
    CombatObjectT_Save(arg, self->unk00);
    AITimer_SaveGame(&self->unk0c, arg);

    uint32_t val = self->unk08;
    void* out = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&val, &out);

    void* ptr = out;
    BGSSaveGameBuffer_SaveFormID(arg, ptr, 0);

    if (ptr != nullptr) {
        RefCounted_1411990b0* rc = reinterpret_cast<RefCounted_1411990b0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_1411990b0

// @f4 0x141199130
// CombatBehaviorSearchInvestigateDoor::LoadGame   combatbehaviorsearch.cpp:1171
namespace f4m_141199140 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two floats read from a source by AITimer_LoadGame (which then adjusts the first when it is out of range).
struct FloatPair
{
	float m_first;   // 0
	float m_second;  // 4
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(FloatPair* a_pair, void* a_source);
void BGSLoadGameBuffer_LoadFormID(void* a_source, unsigned int* a_value);

// A reference-counted pointer at +0, a four-byte value at +8 and a float pair at +0xc, all set from one source by
// CombatBehaviorSearchInvestigateDoor_LoadGame.
struct PointerValuePair_141199140
{
	NiPointer<NiRefObject> m_pointer;  // 00
	unsigned int           m_value;    // 08
	FloatPair              m_pair;     // 0C

	void CombatBehaviorSearchInvestigateDoor_LoadGame(void* a_source);
};

void PointerValuePair_141199140::CombatBehaviorSearchInvestigateDoor_LoadGame(void* a_source)
{
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	AITimer_LoadGame(&m_pair, a_source);
	BGSLoadGameBuffer_LoadFormID(a_source, &m_value);
}
}   // namespace f4m_141199140

// @f4 0x141199420
// CombatBehaviorSearchInvestigateFromCover::SaveGame   combatbehaviorsearch.cpp:1231
namespace f4m_141199430 {
extern "C" {
    void CombatBehaviorIdle_SaveGame(void* param);
    void CombatObjectT_Save(void* param1, void* param2);
}

struct TargetObject {
    void* vtable;
    void* unk_field_8;
};

void CombatBehaviorSearchInvestigateFromCover_SaveGame(TargetObject* self, void* param_rdx) {
    void* param_rdi = param_rdx;
    TargetObject* param_rbx = self;

    CombatBehaviorIdle_SaveGame(self);

    void* arg_rdx = param_rbx->unk_field_8;
    CombatObjectT_Save(param_rdi, arg_rdx);
}
}   // namespace f4m_141199430

// @f4 0x141199460
// CombatBehaviorSearchInvestigateFromCover::LoadGame   combatbehaviorsearch.cpp:1240
namespace f4m_141199470 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load(LoadSource* a_source);

class LoadedObject_141199470;

void CombatBehaviorIdle_LoadGame(LoadedObject_141199470* a_object, LoadSource* a_source);

// Loads the first part through CombatBehaviorIdle_LoadGame, then the object pointer at +0x8 from the source.
class LoadedObject_141199470
{
public:
	void CombatBehaviorSearchInvestigateFromCover_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
};

void LoadedObject_141199470::CombatBehaviorSearchInvestigateFromCover_LoadGame(LoadSource* a_source)
{
	CombatBehaviorIdle_LoadGame(this, a_source);
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_141199470

// @f4 0x141199d80
// CombatBehaviorSearchTakeCover::Exit   combatbehaviorsearch.cpp:1315
namespace f4m_141199d90 {
extern "C" void CombatPath_Fail(void* object);
extern "C" void CombatController_ClearStance(void* object);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The manager's active node.
// src: reasoned name
struct ManagerNode {
    char pad0[0x68];
    void* value;  // +0x68
};

// The per-thread manager.
// src: reasoned name
struct Manager {
    char pad0[0x158];
    ManagerNode* node;  // +0x158
};

// Releases the slot's object and forwards the manager's value.
// src: reasoned name
void ReleaseAndForward(void** slot)
{
    if (*slot != NULL)
        CombatPath_Fail(*slot);
    Manager* manager = static_cast<Manager*>(CombatBehaviorController_pCurrentThread);
    CombatController_ClearStance(manager->node->value);
}
}   // namespace f4m_141199d90

// @f4 0x141199dd0
// CombatBehaviorSearchTakeCover::SaveGame   combatbehaviorsearch.cpp:1347
namespace f4m_141199de0 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorSearchTakeCover_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatObjectT_Save(auiArg1, apThis->u8);
	CombatObjectT_Save(auiArg1, apThis->u10);
	CombatObjectT_Save(auiArg1, apThis->u18);
	CombatObjectT_Save(auiArg1, apThis->u20);
	AITimer_SaveGame(&apThis->k28, auiArg1);
}
}   // namespace f4m_141199de0

// @f4 0x141199e40
// CombatBehaviorSearchTakeCover::LoadGame   combatbehaviorsearch.cpp:1362
namespace f4m_141199e50 {
// src: PC_PDB_2019 0x141199e50 (declaration types; members are read and written at byte offsets)

uint8_t* CombatObjectT_Load(uint8_t*);
void AITimer_LoadGame(uint8_t*, uint8_t*);

void CombatBehaviorSearchTakeCover_LoadGame(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint8_t* r6;
    uint64_t t7;
    int32_t r8;
    uint8_t* r9;
    uint64_t t10;
    int32_t r11;
    uint8_t* r12;
    uint64_t t13;
    int32_t r14;
    r0 = CombatObjectT_Load(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = CombatObjectT_Load(a1);
    t4 = *(uint64_t*)(self + 0x8);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x8) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    r6 = CombatObjectT_Load(a1);
    t7 = *(uint64_t*)(self + 0x10);
    if ((t7 != (uint64_t)r6)) {
        if (((uint64_t)r6 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r6 + 0x8));
            v2 = r6;
        } else {
            v2 = 0;
        }
        *(uint64_t*)(self + 0x10) = (uint64_t)v2;
        if ((t7 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t7) + 0x8))();
            }
        }
    }
    r9 = CombatObjectT_Load(a1);
    t10 = *(uint64_t*)(self + 0x18);
    if ((t10 != (uint64_t)r9)) {
        if (((uint64_t)r9 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r9 + 0x8));
            v3 = r9;
        } else {
            v3 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v3;
        if ((t10 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t10) + 0x8))();
            }
        }
    }
    r12 = CombatObjectT_Load(a1);
    t13 = *(uint64_t*)(self + 0x20);
    if ((t13 != (uint64_t)r12)) {
        if (((uint64_t)r12 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r12 + 0x8));
            v4 = r12;
        } else {
            v4 = 0;
        }
        *(uint64_t*)(self + 0x20) = (uint64_t)v4;
        if ((t13 != (uint64_t)0)) {
            r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            if ((r14 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t13) + 0x8))();
            }
        }
    }
    AITimer_LoadGame((self + 0x28), a1);
}
}   // namespace f4m_141199e50

// @f4 0x14119a1e0
// CombatBehaviorTreeSearch::Initialize   combatbehaviorsearch.cpp:97
namespace f4m_14119a1f0 {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct SearchContext;
struct CoverLocation;
struct Actor;
struct ActorState;
struct CombatGroup;
typedef bool (*BehaviorCallback)(SearchContext*);
struct GameSetting;
struct PredicateNode : TreeNode { BehaviorCallback predicate; };
struct ConditionNode : TreeNode { bool (*predicate)(const ActorState*); bool inverted; };
struct SettingExpression { float (*predicate)(GameSetting*); GameSetting* setting; };
struct SettingNode : TreeNode { SettingExpression expression; };
struct TimedNode : TreeNode { float duration; };
struct ActionExpression { void (*evaluate)(SearchContext*, CoverLocation*); decltype(nullptr) target; };
struct ActionNode : TreeNode { ActionExpression expression; };
struct FlagNode : TreeNode { uint32_t flags; };
struct SearchPriority { uint32_t (*evaluate)(const SearchContext*); };
struct ComparisonExpression { SearchPriority priority; uint32_t operand; };
struct ConditionalComparison : TreeNode { ComparisonExpression expression; bool inverted; };
struct Attacker {};
struct Target {};
struct ActorPair { Attacker attacker; Target target; };
struct ActorPairExpression { float (*evaluate)(Actor*, Actor*); ActorPair pair; };
struct TargetExpression { bool (*evaluate)(const CombatGroup*, Actor*); Target target; };
struct TargetCondition : TreeNode { TargetExpression expression; bool inverted; };
struct ActorPairNode : TreeNode { ActorPairExpression expression; };

struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeNode* CombatBehaviorTree_CreateLink(const char*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_convert(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_op_at(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor(FixedString*, const char*);
void BSFixedString_op_assign(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<T*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(T), 0, false));
}


extern const char DAT_142d770c8;
bool CombatBehaviorContextSearch_CheckForNewSearchLocation(SearchContext*);
void CombatBehaviorContextSearch_SetCoverLocation_2(SearchContext*, CoverLocation*);
extern const char DAT_142d77068;
float GetGameSettingValue(GameSetting*);
extern GameSetting fCombatSearchLookTime;
extern const char DAT_142d73a78;
extern GameSetting fCombatSearchInvestigateTime;
uint32_t CombatBehaviorContextSearch_QCurrentSearchPriority(const SearchContext*);
extern const char DAT_142d77208;
extern const char DAT_142d77008;
extern const char DAT_142d76f48;
extern const char DAT_142d771a8;
bool ActorState_IsInCover(const ActorState*);
extern const char DAT_142d0acd8;
extern const char DAT_142d0b6a8;
extern const char DAT_142d69eb8;
extern const char DAT_142d0ad98;
extern const char DAT_142d76e88;
extern const char DAT_142d76dc8;
extern const char DAT_142d76c48;
extern const char DAT_142d76d08;
extern const char DAT_142d66588;
extern const char DAT_142d0ac18;
extern const char DAT_142d6f528;
extern const char DAT_142d76b88;
bool CombatGroup_GetTargetIdentified(const CombatGroup*, Actor*);
extern const char DAT_142d77148;
float CombatAIFormulas_CalcSearchStartWaitTime(Actor*, Actor*);
extern const char DAT_142d76ac8;
bool CombatGroup_GetTargetObserved(const CombatGroup*, Actor*);
extern const char DAT_142d76a68;

void CombatBehaviorTreeSearch_Initialize(BehaviorTree* tree) {
    PredicateNode* findSearchLocationNode;
    if (PredicateNode* storage = AllocateNode<PredicateNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d770c8;
        storage->predicate = CombatBehaviorContextSearch_CheckForNewSearchLocation;
        findSearchLocationNode = storage;
    } else {
        findSearchLocationNode = 0;
    }
    ActionExpression clearCoverLocationNodeExpression = { CombatBehaviorContextSearch_SetCoverLocation_2, nullptr };
    ActionNode* clearCoverLocationNode;
    if (ActionNode* storage = AllocateNode<ActionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = clearCoverLocationNodeExpression;
        storage->dispatch = &DAT_142d77068;
        clearCoverLocationNode = storage;
    } else {
        clearCoverLocationNode = 0;
    }
    SettingExpression lookingNodeExpression = { GetGameSettingValue, &fCombatSearchLookTime };
    SettingNode* lookingNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = lookingNodeExpression;
        storage->dispatch = &DAT_142d73a78;
        lookingNode = storage;
    } else {
        lookingNode = 0;
    }
    SettingExpression investigatingNodeExpression = { GetGameSettingValue, &fCombatSearchInvestigateTime };
    SettingNode* investigatingNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->expression = investigatingNodeExpression;
        storage->dispatch = &DAT_142d73a78;
        investigatingNode = storage;
    } else {
        investigatingNode = 0;
    }
    SearchPriority priority = { CombatBehaviorContextSearch_QCurrentSearchPriority };
    ComparisonExpression conditionNodeExpression = { priority, 2 };
    ConditionalComparison* conditionNode;
    if (ConditionalComparison* storage = AllocateNode<ConditionalComparison>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d77208;
        storage->expression = conditionNodeExpression;
        storage->inverted = true;
        conditionNode = storage;
    } else {
        conditionNode = 0;
    }
    char investigatingName[260];
    FormatTextBuffer(investigatingName, sizeof(investigatingName), "ConditionalNode - %s", "Investigating");
    FixedString temporaryName;
    BSFixedString_op_assign(&conditionNode->name, BSFixedString_ctor(&temporaryName, investigatingName));
    BSFixedString_dtor(&temporaryName);
    CombatBehaviorTreeNode_AddChild(conditionNode, investigatingNode);
    TreeBranch investigatingBranch;
    CombatBehaviorTree_AddNode(&investigatingBranch, "Investigating", investigatingNode);
    TreeNode* investigatingDoorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d77008;
        investigatingDoorNode = storage;
    } else {
        investigatingDoorNode = 0;
    }
    SettingExpression investigatingFromCoverNodeExpression = { GetGameSettingValue, &fCombatSearchInvestigateTime };
    SettingNode* investigatingFromCoverNode;
    if (SettingNode* storage = AllocateNode<SettingNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d76f48;
        storage->expression = investigatingFromCoverNodeExpression;
        investigatingFromCoverNode = storage;
    } else {
        investigatingFromCoverNode = 0;
    }
    ConditionNode* conditionNode2;
    if (ConditionNode* storage = AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->inverted = true;
        storage->dispatch = &DAT_142d771a8;
        storage->predicate = ActorState_IsInCover;
        conditionNode2 = storage;
    } else {
        conditionNode2 = 0;
    }
    char investigatingFromCoverName[260];
    FormatTextBuffer(investigatingFromCoverName, sizeof(investigatingFromCoverName), "ConditionalNode - %s", "Investigating From Cover");
    FixedString temporaryName2;
    BSFixedString_op_assign(&conditionNode2->name, BSFixedString_ctor(&temporaryName2, investigatingFromCoverName));
    BSFixedString_dtor(&temporaryName2);
    CombatBehaviorTreeNode_AddChild(conditionNode2, investigatingFromCoverNode);
    TreeBranch investigatingFromCoverBranch;
    CombatBehaviorTree_AddNode(&investigatingFromCoverBranch, "Investigating From Cover", investigatingFromCoverNode);
    TreeNode* investigateSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        investigateSelectorNode = storage;
    } else {
        investigateSelectorNode = 0;
    }
    TreeNode* failSearchNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0b6a8;
        failSearchNode = storage;
    } else {
        failSearchNode = 0;
    }
    TimedNode* searchIdleNode;
    if (TimedNode* storage = AllocateNode<TimedNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->duration = 0.25f;
        storage->dispatch = &DAT_142d69eb8;
        searchIdleNode = storage;
    } else {
        searchIdleNode = 0;
    }
    TreeNode* idleSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ad98;
        idleSequenceNode = storage;
    } else {
        idleSequenceNode = 0;
    }
    FlagNode* searchCenterNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->flags = 1;
        storage->dispatch = &DAT_142d76e88;
        searchCenterNode = storage;
    } else {
        searchCenterNode = 0;
    }
    FlagNode* searchWanderNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->flags = 1;
        storage->dispatch = &DAT_142d76dc8;
        searchWanderNode = storage;
    } else {
        searchWanderNode = 0;
    }
    FlagNode* searchUnimportantLocationNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d76c48;
        storage->flags = 1;
        searchUnimportantLocationNode = storage;
    } else {
        searchUnimportantLocationNode = 0;
    }
    FlagNode* searchNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->flags = 2;
        storage->dispatch = &DAT_142d76d08;
        searchNode = storage;
    } else {
        searchNode = 0;
    }
    FlagNode* searchLocationNode;
    if (FlagNode* storage = AllocateNode<FlagNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d76c48;
        storage->flags = 2;
        searchLocationNode = storage;
    } else {
        searchLocationNode = 0;
    }
    TreeNode* searchSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        searchSelectorNode = storage;
    } else {
        searchSelectorNode = 0;
    }
    TreeNode* searchSequenceNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ad98;
        searchSequenceNode = storage;
    } else {
        searchSequenceNode = 0;
    }
    TreeNode* searchParallelNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d66588;
        searchParallelNode = storage;
    } else {
        searchParallelNode = 0;
    }
    TreeNode* searchRepeatNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ac18;
        searchRepeatNode = storage;
    } else {
        searchRepeatNode = 0;
    }
    TreeNode* forceSuccessNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6f528;
        forceSuccessNode = storage;
    } else {
        forceSuccessNode = 0;
    }
    TreeNode* takeCoverNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d76b88;
        takeCoverNode = storage;
    } else {
        takeCoverNode = 0;
    }
    TargetExpression conditionNode3Expression = { CombatGroup_GetTargetIdentified, Target() };
    TargetCondition* conditionNode3;
    if (TargetCondition* storage = AllocateNode<TargetCondition>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->inverted = true;
        storage->dispatch = &DAT_142d77148;
        storage->expression = conditionNode3Expression;
        conditionNode3 = storage;
    } else {
        conditionNode3 = 0;
    }
    char takeCoverName[260];
    FormatTextBuffer(takeCoverName, sizeof(takeCoverName), "ConditionalNode - %s", "Take Cover");
    FixedString temporaryName3;
    BSFixedString_op_assign(&conditionNode3->name, BSFixedString_ctor(&temporaryName3, takeCoverName));
    BSFixedString_dtor(&temporaryName3);
    CombatBehaviorTreeNode_AddChild(conditionNode3, takeCoverNode);
    TreeBranch takeCoverBranch;
    CombatBehaviorTree_AddNode(&takeCoverBranch, "Take Cover", takeCoverNode);
    ActorPairExpression waitToStartSearchNodeExpression;
    waitToStartSearchNodeExpression.evaluate = CombatAIFormulas_CalcSearchStartWaitTime;
    ActorPairNode* waitToStartSearchNode;
    if (ActorPairNode* storage = AllocateNode<ActorPairNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d76ac8;
        storage->expression = waitToStartSearchNodeExpression;
        waitToStartSearchNode = storage;
    } else {
        waitToStartSearchNode = 0;
    }
    TargetExpression conditionNode4Expression = { CombatGroup_GetTargetObserved, Target() };
    TargetCondition* conditionNode4;
    if (TargetCondition* storage = AllocateNode<TargetCondition>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->inverted = true;
        storage->dispatch = &DAT_142d77148;
        storage->expression = conditionNode4Expression;
        conditionNode4 = storage;
    } else {
        conditionNode4 = 0;
    }
    char waitToStartSearchName[260];
    FormatTextBuffer(waitToStartSearchName, sizeof(waitToStartSearchName), "ConditionalNode - %s", "Wait to Start Search");
    FixedString temporaryName4;
    BSFixedString_op_assign(&conditionNode4->name, BSFixedString_ctor(&temporaryName4, waitToStartSearchName));
    BSFixedString_dtor(&temporaryName4);
    CombatBehaviorTreeNode_AddChild(conditionNode4, waitToStartSearchNode);
    TreeBranch waitToStartSearchBranch;
    CombatBehaviorTree_AddNode(&waitToStartSearchBranch, "Wait to Start Search", waitToStartSearchNode);
    TreeNode* searchStartSelectorNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        searchStartSelectorNode = storage;
    } else {
        searchStartSelectorNode = 0;
    }
    TreeNode* searchSequenceNode2;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ad98;
        searchSequenceNode2 = storage;
    } else {
        searchSequenceNode2 = 0;
    }
    TreeNode* searchContextNode;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d76a68;
        searchContextNode = storage;
    } else {
        searchContextNode = 0;
    }
    TreeBranch findSearchLocationBranch;
    TreeBranch* findSearchLocationBranchResult = CombatBehaviorTree_AddNode(&findSearchLocationBranch, "!Find Search Location", findSearchLocationNode);
    TreeBranch clearCoverLocationBranch;
    TreeBranch* clearCoverLocationBranchResult = CombatBehaviorTree_AddNode(&clearCoverLocationBranch, "!Clear Cover Location", clearCoverLocationNode);
    TreeBranch lookingBranch;
    TreeBranch* lookingBranchResult = CombatBehaviorTree_AddNode(&lookingBranch, "Looking", lookingNode);
    TreeBranch investigatingDoorBranch;
    TreeBranch* investigatingDoorBranchResult = CombatBehaviorTree_AddNode(&investigatingDoorBranch, "Investigating Door", investigatingDoorNode);
    TreeBranch* investigatingFromCoverBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(&investigatingFromCoverBranch, investigatingDoorBranchResult);
    investigatingFromCoverBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(investigatingFromCoverBranchTree, &investigatingBranch);
    investigatingFromCoverBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(investigatingFromCoverBranchTree, lookingBranchResult);
    TreeBranch investigateSelectorBranch;
    TreeBranch* investigateSelectorBranchResult = CombatBehaviorTree_AddNode(&investigateSelectorBranch, "Investigate Selector", investigateSelectorNode);
    TreeBranch* investigateSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_at(investigateSelectorBranchResult, investigatingFromCoverBranchTree);
    TreeBranch failSearchBranch;
    TreeBranch* failSearchBranchResult = CombatBehaviorTree_AddNode(&failSearchBranch, "Fail Search", failSearchNode);
    TreeBranch searchIdleBranch;
    TreeBranch* searchIdleBranchResult = CombatBehaviorTree_AddNode(&searchIdleBranch, "Search Idle", searchIdleNode);
    TreeBranch* searchIdleBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchIdleBranchResult, failSearchBranchResult);
    TreeBranch idleSequenceBranch;
    TreeBranch* idleSequenceBranchResult = CombatBehaviorTree_AddNode(&idleSequenceBranch, "Idle Sequence", idleSequenceNode);
    TreeBranch* idleSequenceBranchTree = CombatBehaviorTree_TreeBuilder_op_at(idleSequenceBranchResult, searchIdleBranchTree);
    TreeBranch searchCenterBranch;
    TreeBranch* searchCenterBranchResult = CombatBehaviorTree_AddNode(&searchCenterBranch, "Search Center", searchCenterNode);
    TreeBranch searchWanderBranch;
    TreeBranch* searchWanderBranchResult = CombatBehaviorTree_AddNode(&searchWanderBranch, "Search Wander", searchWanderNode);
    TreeBranch searchUnimportantLocationBranch;
    TreeBranch* searchUnimportantLocationBranchResult = CombatBehaviorTree_AddNode(&searchUnimportantLocationBranch, "Search Unimportant Location", searchUnimportantLocationNode);
    TreeBranch searchBranch;
    TreeBranch* searchBranchResult = CombatBehaviorTree_AddNode(&searchBranch, "Search", searchNode);
    TreeBranch searchLocationBranch;
    TreeBranch* searchLocationBranchResult = CombatBehaviorTree_AddNode(&searchLocationBranch, "Search Location", searchLocationNode);
    TreeBranch* searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchLocationBranchResult, searchBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchLocationBranchTree, searchUnimportantLocationBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchLocationBranchTree, searchWanderBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchLocationBranchTree, searchCenterBranchResult);
    searchLocationBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchLocationBranchTree, idleSequenceBranchTree);
    TreeBranch searchSelectorBranch;
    TreeBranch* searchSelectorBranchResult = CombatBehaviorTree_AddNode(&searchSelectorBranch, "Search Selector", searchSelectorNode);
    TreeBranch* searchSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_at(searchSelectorBranchResult, searchLocationBranchTree);
    searchSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchSelectorBranchTree, investigateSelectorBranchTree);
    searchSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchSelectorBranchTree, clearCoverLocationBranchResult);
    TreeBranch searchSequenceBranch;
    TreeBranch* searchSequenceBranchResult = CombatBehaviorTree_AddNode(&searchSequenceBranch, "Search Sequence", searchSequenceNode);
    TreeBranch* searchSequenceBranchTree = CombatBehaviorTree_TreeBuilder_op_at(searchSequenceBranchResult, searchSelectorBranchTree);
    searchSequenceBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchSequenceBranchTree, findSearchLocationBranchResult);
    TreeBranch searchParallelBranch;
    TreeBranch* searchParallelBranchResult = CombatBehaviorTree_AddNode(&searchParallelBranch, "Search Parallel", searchParallelNode);
    TreeBranch* searchParallelBranchTree = CombatBehaviorTree_TreeBuilder_op_at(searchParallelBranchResult, searchSequenceBranchTree);
    TreeBranch searchRepeatBranch;
    TreeBranch* searchRepeatBranchResult = CombatBehaviorTree_AddNode(&searchRepeatBranch, "Search Repeat", searchRepeatNode);
    TreeBranch* searchRepeatBranchTree = CombatBehaviorTree_TreeBuilder_op_at(searchRepeatBranchResult, searchParallelBranchTree);
    TreeBranch forceSuccessBranch;
    TreeBranch* forceSuccessBranchResult = CombatBehaviorTree_AddNode(&forceSuccessBranch, "Force Success", forceSuccessNode);
    TreeBranch* waitToStartSearchBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(&waitToStartSearchBranch, &takeCoverBranch);
    waitToStartSearchBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(waitToStartSearchBranchTree, forceSuccessBranchResult);
    TreeBranch searchStartSelectorBranch;
    TreeBranch* searchStartSelectorBranchResult = CombatBehaviorTree_AddNode(&searchStartSelectorBranch, "Search Start Selector", searchStartSelectorNode);
    TreeBranch* searchStartSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_at(searchStartSelectorBranchResult, waitToStartSearchBranchTree);
    searchStartSelectorBranchTree = CombatBehaviorTree_TreeBuilder_op_convert(searchStartSelectorBranchTree, searchRepeatBranchTree);
    TreeBranch searchSequenceBranch2;
    TreeBranch* searchSequenceBranch2Result = CombatBehaviorTree_AddNode(&searchSequenceBranch2, "Search Sequence", searchSequenceNode2);
    TreeBranch* searchSequenceBranch2Tree = CombatBehaviorTree_TreeBuilder_op_at(searchSequenceBranch2Result, searchStartSelectorBranchTree);
    TreeBranch searchContextBranch;
    TreeBranch* searchContextBranchResult = CombatBehaviorTree_AddNode(&searchContextBranch, "Search Context", searchContextNode);
    TreeBranch* searchContextBranchTree = CombatBehaviorTree_TreeBuilder_op_at(searchContextBranchResult, searchSequenceBranch2Tree);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(searchContextBranchTree);
    CombatBehaviorTree_CreateTree(tree, root);
    searchContextBranch.Release();
    searchSequenceBranch2.Release();
    searchStartSelectorBranch.Release();
    waitToStartSearchBranch.Release();
    takeCoverBranch.Release();
    forceSuccessBranch.Release();
    searchRepeatBranch.Release();
    searchParallelBranch.Release();
    searchSequenceBranch.Release();
    searchSelectorBranch.Release();
    searchLocationBranch.Release();
    searchBranch.Release();
    searchUnimportantLocationBranch.Release();
    searchWanderBranch.Release();
    searchCenterBranch.Release();
    idleSequenceBranch.Release();
    searchIdleBranch.Release();
    failSearchBranch.Release();
    investigateSelectorBranch.Release();
    investigatingFromCoverBranch.Release();
    investigatingDoorBranch.Release();
    investigatingBranch.Release();
    lookingBranch.Release();
    clearCoverLocationBranch.Release();
    findSearchLocationBranch.Release();
}
}   // namespace f4m_14119a1f0

// @f4 0x14119b8f0
// CombatPathingGoalPolicySearch::LoadGame   combatbehaviorsearch.cpp:332
namespace f4m_14119b900 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt) {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& ahHandle);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
};

// A global point in uninitialized data (set at run time); GoalLocation is reset to it after a load.
extern NiPoint3 NiPoint3_ZERO;

class CombatPathingGoalPolicy {
public:
    virtual ~CombatPathingGoalPolicy();
};

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
    NiPoint3 SearchLocation;
    NiPoint3 GoalLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// src: PC_PDB_2019 0x14119b900
void CombatPathingGoalPolicySearch::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    const unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoreLocationArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&IgnoreLocationArray[i], sizeof(NiPoint3), sizeof(float));
    }
    apLoadGameBuffer->LoadDataEndian(&SearchLocation, sizeof(NiPoint3), sizeof(float));
    GoalLocation = NiPoint3_ZERO;
}
}   // namespace f4m_14119b900

// @f4 0x14119b9c0
// CombatPathingGoalPolicySearch::operator=   combatbehaviorsearch.cpp:312
namespace f4m_14119b9d0 {
extern "C" void BSTArray_CopyTo(void* dst, void* src);
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);

struct Cls_14119b9d0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[0x18];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c[0xc];
    uint8_t unk48[1];
};

struct RefCounted_14119b9d0 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void CombatPathingGoalPolicySearch_op_assign(Cls_14119b9d0* self, Cls_14119b9d0* other)
{
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14119b9d0*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14119b9d0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    BSTArray_CopyTo(&other->unk18[0], &self->unk18[0]);
    self->unk30 = other->unk30;
    self->unk34 = other->unk34;
    self->unk38 = other->unk38;
    BSTSmartPointer_op_assign(&self->unk48[0], &other->unk48[0]);
}
}   // namespace f4m_14119b9d0

// @f4 0x14119ba50
// CombatSearchLockData::CanTraverse   combatbehaviorsearch.cpp:360
namespace f4m_14119ba60 {
// src: PC_PDB_2019 0x14119ba60
// CombatSearchLockData::CanTraverse: a searching combatant only passes doors whose reference resolves to a door form
// without the 0x20 door flag; those are then judged by the plain pathing lock rules.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm
{
    char pad00[0x1a];
    unsigned char formType;
};

struct TESObjectDOOR : TESForm
{
    char pad1b[0x130 - 0x1b];
    unsigned char cFlags;
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject handleRefObject;
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* pObject;
};

bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPtr);

template <class T, class U>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle;

inline TESObjectREFR* GetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    SmartPtr_14000ac90 sp;
    sp.pObject = 0;
    ResolveHandle_14000ac90(&arHandle.uiHandle, sp);
    return sp.pObject;
}

class PathingDoor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;
};

class BSPathingDoor : public PathingDoor
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

class CombatSearchLockData : public PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

bool CombatSearchLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                                       float& arfCost) const
{
    bool bResult = false;
    TESObjectREFR* pDoorRef = GetRef(arspDoor->QDoor());
    if (pDoorRef)
    {
        const TESForm* pForm = pDoorRef->pObjectReference;
        if (pForm->formType == 0x20 && !(static_cast<const TESObjectDOOR*>(pForm)->cFlags & 0x20))
            bResult = PathingLockData::CanTraverse(arspDoor, arfCost);
        pDoorRef->handleRefObject.DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_14119ba60

// @f4 0x14119bb00
// CombatPathingGoalPolicySearchWander::IsGoal   combatbehaviorsearch.cpp:523
namespace f4m_14119bb10 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;
};

class Actor;

// src: symbol map (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return m_pointer; }

    T* m_pointer;
};

// src: PC_PDB_2019 (BSNavmesh)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    // src: reasoned name (slot 1, the ID the LOS map is keyed by)
    virtual uint32_t GetNavmeshID() const = 0;
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;            // 00 (reasoned name)
    uint16_t usTriangle;            // 08 (reasoned name)
    uint8_t pad0a[0x10 - 0x0a];
    NiPoint3 Location;              // 10 (reasoned name)
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                // 20
    uint16_t usUserData;            // 24
    uint8_t ucGoalIndex;            // 26
    uint8_t Flags;                  // 27
};

// src: symbol map (BSPathingLOSMap)
class BSPathingLOSMap
{
public:
    char GetAt(uint32_t auiNavmeshID, uint16_t ausTriangle) const;
};

class BSPathingLOSGridMap;

// src: symbol map (CombatThreatMap)
class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor> ahActor, const NiPoint3& arLocation, float afRadius,
                                 float afTime) const;
};

extern CombatThreatMap* DAT_1458d3478;  // CombatThreatMap::pinstanceS

// src: symbol map (CombatPathingRequest)
class CombatPathingRequest
{
public:
    float GetSpeed() const;

    uint8_t pad00[0x10];
    NiPoint3 StartLocation;             // 10 (reasoned name)
    uint8_t pad1c[0xc0 - 0x1c];
    float fActorRadius;                 // c0 (reasoned name)
    uint8_t padc4[0x140 - 0xc4];
    BSPointerHandle<Actor> hActor;      // 140 (reasoned name)
};

// stand-in: the navmesh search a goal policy belongs to
class CombatNavmeshSearch
{
public:
    uint8_t pad000[0x170];
    CombatPathingRequest* pRequest;     // 170 (reasoned name)
    uint8_t pad178[0x1c0 - 0x178];
    void* pGoalNode;                    // 1c0 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    // src: reasoned names
    enum RESULT
    {
        RESULT_REJECT = 0,
        RESULT_CONTINUE = 1,
        RESULT_GOAL = 2,
    };

    CombatNavmeshSearch* pSearch;       // 00 (reasoned name)
};

extern float DAT_143723c18;             // minimum wander distance

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: PC_PDB_2019 0x14119bb10
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicySearchWander::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    const CombatPathingRequest* request = pSearch->pRequest;
    const float dx = arNode.Location.x - request->StartLocation.x;
    const float dy = arNode.Location.y - request->StartLocation.y;
    const float dz = arNode.Location.z - request->StartLocation.z;
    if (dx * dx + dy * dy + dz * dz > DAT_143723c18 * DAT_143723c18) {
        const float distance = arNode.fDistance;
        const CombatThreatMap* threatMap = DAT_1458d3478;
        const float radius = request->fActorRadius;
        if (!threatMap->CheckLocationForThreats(request->hActor, arNode.Location, radius, distance / request->GetSpeed())) {
            if (spLOSMap.get() && spLOSMap.get()->GetAt(arNode.pNavmesh->GetNavmeshID(), arNode.usTriangle) == 0x7f) {
                if (!pSearch->pGoalNode)
                    return RESULT_GOAL;
            } else {
                return RESULT_CONTINUE;
            }
        }
        return RESULT_REJECT;
    }
    return RESULT_REJECT;
}
}   // namespace f4m_14119bb10

// @f4 0x14119bf00
// CombatPathingGoalPolicySearchWander::LoadGame   combatbehaviorsearch.cpp:585
namespace f4m_14119bf10 {
uint64_t BGSLoadGameBuffer_LoadFormID_2(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t CombatPathingGoalPolicySearchWander_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadFormID_2(arg2, arg1 + 0x8);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x18, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
}
}   // namespace f4m_14119bf10

// @f4 0x14119bf70
// CombatPathingGoalPolicyInvestigateLocation::SaveGame   combatbehaviorsearch.cpp:733
namespace f4m_14119bf80 {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void CombatPathingGoalPolicyFindCover_SaveGame(Object* object, Array* array);
void BGSSaveGameBuffer_ExpandBuffer(Array* array, uint32_t size);

void CombatPathingGoalPolicyInvestigateLocation_SaveGame(Object* object, Array* array)
{
    CombatPathingGoalPolicyFindCover_SaveGame(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        BGSSaveGameBuffer_ExpandBuffer(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace f4m_14119bf80

// @f4 0x14119bfd0
// CombatPathingGoalPolicyInvestigateLocation::LoadGame   combatbehaviorsearch.cpp:743
namespace f4m_14119bfe0 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

void CombatPathingGoalPolicyFindCover_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatPathingGoalPolicyInvestigateLocation_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingGoalPolicyFindCover_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k38, 4, 4);
}
}   // namespace f4m_14119bfe0

// @f4 0x14119c020
// <lambda_bb001de6bb1a469e9832485efb6ce594>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14119c030 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bb001de6_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14119c030

// @f4 0x14119c130
// <lambda_cdf753d6f6ea2f3312b8e24382eacbfd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14119c140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_cdf753d6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14119c140

// @f4 0x14119c150
// <lambda_cdf753d6f6ea2f3312b8e24382eacbfd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14119c160 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_cdf753d6(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14119c160

// @f4 0x14119c280
// <lambda_68147b7cce9d7b562cd40014d1478de9>::operator()   combatsharedpath.inl:260
namespace f4m_14119c290 {
struct Reference_140853bf0;

struct Object_14119c290 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14119c290 handleRef;
};

struct PathSource_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14119c290* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14119c290 {
    Params_14119c290* params;
};

struct __declspec(align(16)) ReferenceHolder_14119c290 {
    Reference_14119c290* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_14119c290(const PathSource_14119c290* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14119c290(const Filter_14119c290* self, Reference_14119c290* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_14119c290(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c290
int lambda_68147b7c_op_call(Filter_14119c290* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14119c290 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_14119c290* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14119c290(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14119c290

// @f4 0x14119c350
// <lambda_e79d110193f10f444082ac567543cd23>::operator()   combatsharedpath.inl:260
namespace f4m_14119c360 {
struct Reference_140853bf0;

struct Object_14119c360 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14119c360 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14119c360 handleRef;
};

struct PathSource_14119c360 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14119c360 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14119c360* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14119c360 {
    Params_14119c360* params;
};

struct __declspec(align(16)) ReferenceHolder_14119c360 {
    Reference_14119c360* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_14119c360(const PathSource_14119c360* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14119c360(const Filter_14119c360* self, Reference_14119c360* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_14119c360(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c360
int lambda_e79d1101_op_call(Filter_14119c360* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14119c360 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_14119c360* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14119c360(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14119c360

// @f4 0x14119cd40
// CombatBehaviorStack::Allocate<CombatBehaviorSearchCenter>   combatbehaviorstack.inl:74
namespace f4m_14119cd50 {
struct Elem8_14119cd50 { uint64_t unk00_64; };

struct Iter_14119cd50 {
    void* arr;
    uint32_t off;
    Iter_14119cd50(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_14119cd50 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_14119cd50 CombatBehaviorStack_Allocate();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_14119cd50 Arr_14119cd50::CombatBehaviorStack_Allocate() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_14119cd50 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_14119cd50* p = reinterpret_cast<Elem8_14119cd50*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_14119cd50

// @f4 0x14119d050
// CombatBehaviorStack::Allocate<CombatBehaviorSearchWander>   combatbehaviorstack.inl:74
namespace f4m_14119d060 {
struct Elem8_14119d060 { uint64_t unk00_64; };

struct Iter_14119d060 {
    void* arr;
    uint32_t off;
    Iter_14119d060(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_14119d060 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter_14119d060 CombatBehaviorStack_Allocate_6();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_14119d060 Arr_14119d060::CombatBehaviorStack_Allocate_6() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_14119d060 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_14119d060* p = reinterpret_cast<Elem8_14119d060*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_14119d060

// @f4 0x14119d180
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_68147b7cce9d7b562cd40014d1478de9> >   bstarray.h:614
namespace f4m_14119d190 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x40];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14119d190

// @f4 0x14119d390
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_e79d110193f10f444082ac567543cd23> >   bstarray.h:614
namespace f4m_14119d3a0 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_14119d3a0

// @f4 0x14119e7f0
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>   combatpathutilities.h:59
namespace f4m_14119e800 {
uint64_t CombatPathUtilities_CreateGenericPath_4(uint64_t object, uint64_t source, uint64_t count, __m128* result, uint64_t value);

uint64_t CombatPathUtilities_CreateGenericPath_5(uint64_t object, uint64_t source, uint64_t count, uint64_t value)
{
    __m128 result;
    return CombatPathUtilities_CreateGenericPath_4(object, source, count, &result, value);
}
}   // namespace f4m_14119e800

// @f4 0x14119e810
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>   combatpathutilities.inl:19
namespace f4m_14119e820 {
struct Flags_14119e820 {
    int64_t val;
};

struct RefObj_14119e820 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14119e820 {
    RefObj_14119e820* ptr;
    SmartPtr_14119e820() : ptr(0) {}
    ~SmartPtr_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_14119e820 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14119e820 {
    RefObj2_14119e820* ptr;
    SmartPtr2_14119e820(const SmartPtr2_14119e820& o) : ptr(o.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr2_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14119e820 {
    RefObj2_14119e820* ptr;
    RawSmartPtr2_14119e820() {}
    ~RawSmartPtr2_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14119e820 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_14119e820() : f0(0x10000), f4(0) {}
};

struct SearchStd_14119e820 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14119e820 flags;
    SearchStd_14119e820() : u00(0), u08(0), flags() {}
    SearchStd_14119e820(const SearchStd_14119e820& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14119e820 {
};

struct Ref80_14119e820 { uint64_t d[16]; long rc; };
struct Ref70_14119e820 { uint64_t d[14]; long rc; };
struct SP80_14119e820 {
    Ref80_14119e820* p;
    SP80_14119e820(const SP80_14119e820& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct SP70_14119e820 {
    Ref70_14119e820* p;
    SP70_14119e820(const SP70_14119e820& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct Goal_14119e820;
extern "C" void CombatPathingGoalPolicySearchWander_dtor(Goal_14119e820* self);
struct Goal_14119e820 {
    uint64_t u00;
    uint32_t u08;
    SP80_14119e820 p10;
    float f18, f1c, f20;
    SP70_14119e820 p28;
    Goal_14119e820(const Goal_14119e820& o) : u00(o.u00), u08(o.u08), p10(o.p10), f18(o.f18), f1c(o.f1c), f20(o.f20), p28(o.p28) {}
    ~Goal_14119e820() { CombatPathingGoalPolicySearchWander_dtor(this); }
};
struct Req_14119e820 {
    SmartPtr_14119e820 sp;
    Goal_14119e820 goal;
    SearchStd_14119e820 search;
    Req_14119e820(const Goal_14119e820& g, const SearchStd_14119e820& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_3(void* actor, const Req_14119e820& req, const DestNone_14119e820& dest, Flags_14119e820 flags);
// src: PC_PDB_2019 0x14119e820
void* CombatPathUtilities_CreateGenericPath_4(void* actor, const Goal_14119e820& goal, const SearchStd_14119e820& search, const DestNone_14119e820& dest, Flags_14119e820 flags) {
    Req_14119e820 req(goal, search);
    return CombatPathUtilities_CreateCombatPath_3(actor, req, dest, flags);
}
}   // namespace f4m_14119e820

// @f4 0x14119f050
// Find<BSFastNavmeshEdgeHandle,<lambda_c884619e5711f6f785ad32619985ea97>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14119f060 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14119f060(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119f060

// @f4 0x1411a1ce0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,Co   combatpathbuilder.inl:203
namespace f4m_1411a1cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x168];
    Object3* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4u];
    Object4* m1d0;
    void* m1d8;
    void* m1e0;
    uint8_t pad1e8[0x28];
    unsigned char m210;
};

struct Object2
{
    Object5* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    float m18;
    unsigned char m1c;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    char pad0[0x170];
    void* m170;
};

struct Object5
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" unsigned char DAT_142d775c8[];
float CombatTunnelPathController_CalculateTunnelCost(void*);
void* CombatCoverSearch_SetRequest(void*, void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);
void* CombatPathingSearchPolicyStandard_Setup(Object2*, void*);

void* CombatNavmeshSearchT_ctor(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m1e0 = 0;
    Object2* sub = (Object2*)&apArg1->m210;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m18 = 0.0f;
    sub->m1c = 0;
    sub->m10 = 0x10000;
    Object3* value3 = apArg1->m170;
    apArg1->m0 = DAT_142d775c8;
    unsigned char result2 = value3->vf8(apArg1);
    if (!result2)
    {
        apArg1->m1c8 = 2;
    }
    void* value5 = apArg1->m1d8;
    (&apArg1->m1d0)[0] = (Object4 *)(apArg1);
    CombatCoverSearch_SetRequest(value5, apArg1->m170);
    Object4* value7 = apArg1->m1d0;
    (&apArg1->m1e0)[0] = apArg1;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1e0, value7->m170);
    CombatPathingSearchPolicyStandard_Setup(sub, apArg1);
    float result6;
    auto t1 = sub->m0->m170;
    result6 = CombatTunnelPathController_CalculateTunnelCost(t1);
    (&sub->m1c)[0] = 0;
    (&sub->m18)[0] = result6;
    return apArg1;
}
}   // namespace f4m_1411a1cf0

// @f4 0x1411a25a0
// CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>
namespace f4m_1411a25b0 {
// A reference-counted object whose counter follows the vftable.
struct CountedAt8 {
    void* vftable;          // +0x00
    long refCount;          // +0x08
};

// A reference-counted object whose counter sits deep in the structure.
struct CountedAt80 {
    uint64_t header[16];    // +0x00 .. +0x7F
    long refCount;          // +0x80
};

// A reference-counted object with a shorter header before its counter.
struct CountedAt70 {
    uint64_t header[14];    // +0x00 .. +0x6F
    long refCount;          // +0x70
};

// The record this routine copies.  The three owned pointers each carry a
// separate reference that has to be retained by the destination.
struct CopyRecord {
    CountedAt8* first;      // +0x00
    void* auxiliary;        // +0x08
    uint32_t flags;         // +0x10
    CountedAt80* second;    // +0x18
    uint32_t field20;       // +0x20
    uint32_t field24;       // +0x24
    uint32_t field28;       // +0x28
    CountedAt70* third;     // +0x30
    uint64_t field38;       // +0x38
    uint64_t field40;       // +0x40
    uint64_t field48;       // +0x48
};

// Copy-assigns a record, retaining each of the referenced objects.
CopyRecord* CombatPathRequestGeneric_ctor(CopyRecord* self, const CopyRecord* source)
{
    self->first = source->first;
    CountedAt8* firstRef = source->first;
    if (firstRef)
        _InterlockedIncrement(&firstRef->refCount);

    self->auxiliary = source->auxiliary;
    self->flags = source->flags;

    self->second = source->second;
    CountedAt80* secondRef = source->second;
    if (secondRef)
        _InterlockedIncrement(&secondRef->refCount);

    self->field20 = source->field20;
    self->field24 = source->field24;
    self->field28 = source->field28;

    self->third = source->third;
    CountedAt70* thirdRef = source->third;
    if (thirdRef)
        _InterlockedIncrement(&thirdRef->refCount);

    self->field38 = source->field38;
    self->field40 = source->field40;
    self->field48 = source->field48;

    return self;
}
}   // namespace f4m_1411a25b0

// @f4 0x1411a2620
// CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>   combatpath.h:476
namespace f4m_1411a2630 {
// Objects counted at +0x80 and +0x70.
struct CountedA1411a2630 {
    char pad00[0x80];
    long refCount;  // 80
};
struct CountedB1411a2630 {
    char pad00[0x70];
    long refCount;  // 70
};

// Smart pointers (copying takes a reference).
struct PointerA1411a2630 {
    PointerA1411a2630(const PointerA1411a2630& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedA1411a2630* object;
};
struct PointerB1411a2630 {
    PointerB1411a2630(const PointerB1411a2630& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedB1411a2630* object;
};

struct Record1411a2630 {
    uint64_t id;          // 00
    uint32_t kind;        // 08
    PointerA1411a2630 a;  // 10
    uint32_t values[3];   // 18
    PointerB1411a2630 b;  // 28
};

struct Extra1411a2630 {
    uint64_t data[3];
};

// A queued node: link, record, extra data.
struct Node1411a2630 {
    Node1411a2630(const Record1411a2630& record, const Extra1411a2630& extra);

    Node1411a2630* next;     // 00
    Record1411a2630 record;  // 08
    Extra1411a2630 extra;    // 38
};

// CombatPathRequestGeneric_ctor_7 - constructor: an unlinked node holding copies of `record` and `extra`.
Node1411a2630::Node1411a2630(const Record1411a2630& record, const Extra1411a2630& extra)
    : next(NULL), record(record), extra(extra)
{
}
}   // namespace f4m_1411a2630

// @f4 0x1411a3520
// CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>   combatpathingrequestgeneric.h:59
namespace f4m_1411a3530 {
uint64_t CombatPathingRequest_ctor();
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

extern unsigned char DAT_142d76128[];

uint64_t CombatPathingRequestGeneric_ctor_4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    CombatPathingRequest_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d76128);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = value391;
    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x170) = value491;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x178) = value581;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value691 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value691)->value);
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x180) = value851;
    const uint32_t value941 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = value941;
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x188) = value1031;
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x190) = value1121;
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    if (!(value1231 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1231)->value);
    }
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x198) = value1361;
    const uint64_t value1461 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1a0) = value1461;
    const uint64_t value1571 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1a8) = value1571;
    return arg1;
}
}   // namespace f4m_1411a3530

// @f4 0x1411a3640
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearc   combatblackboard.inl:580
namespace f4m_1411a3650 {
struct FieldInitializer
{
    typedef void (*InitializeMethod)(const FieldInitializer*, void*);
    const void* const* methods;
    const char* name;
    uint32_t offset;

    void Initialize(void* field) const
    {
        reinterpret_cast<InitializeMethod>(methods[3])(this, field);
    }
};

struct InitializationRegistry
{
    FieldInitializer** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t payloadAlignment;
    uint32_t payloadSize;
};

struct InitializableObject
{
    void* methods;
    void* owner;
    void* state;
    void* context;
    void* metadata;
    void* storage;
};

const InitializationRegistry* BSTSingletonImplicit_QInstance();

InitializableObject* CombatStaticBlackboard_ctor(InitializableObject* object)
{
    const InitializationRegistry* registry = BSTSingletonImplicit_QInstance();
    if (registry->count)
    {
        memset(object + 1, 0, registry->payloadSize);
        for (uint32_t index = 0; index < registry->count; ++index)
        {
            const FieldInitializer* initializer = registry->entries[index];
            initializer->Initialize(reinterpret_cast<uint8_t*>(object) + initializer->offset);
        }
    }
    return object;
}
}   // namespace f4m_1411a3650

// @f4 0x1411a36e0
// CombatBehaviorContextSearch::CombatBehaviorContextSearch   combatbehaviorsearch.h:43
namespace f4m_1411a36f0 {
// src: PC_PDB_2019 0x1411a36f0
// CombatBehaviorContextSearch::CombatBehaviorContextSearch(): the static blackboard base, then no cover location,
// the investigate location at the default point, and the interrupt timer / search timestamp cleared to -FLT_MAX.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // default point

class TESWorldSpace;
class CombatCoverLocation;
class CombatBehaviorContextBase;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    BGSWorldLocation() : Location(NiPoint3_ZERO), pWorldSpace(0) {}
    NiPoint3 Location;              // +00
    TESWorldSpace* pWorldSpace;     // +10
};

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fStartTime;   // +00
    float fTargetTime;  // +04
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
    float fTimeStamp;   // +00
};

template <class Context, class Base> class CombatBehaviorStaticBlackboardBase;

// src: PC_PDB_2019 (CombatStaticBlackboard<T>)
template <class T>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};

// src: PC_PDB_2019 (CombatBehaviorContext<T>)
template <class T>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

// src: PC_PDB_2019 (CombatBehaviorContextSearch)
class CombatBehaviorContextSearch : public CombatBehaviorContext<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorContextSearch();

    NiPointer<CombatCoverLocation> spCoverLocation;     // +00
    BGSWorldLocation InvestigateLocation;               // +08
    AITimer CheckInterruptTimer;                        // +20
    AITimeStamp fCurrentSearchStartTimeStamp;           // +28
    unsigned int uiCurrentSearchPriority;               // +2c
};

CombatBehaviorContextSearch::CombatBehaviorContextSearch() : uiCurrentSearchPriority(0)
{
}
}   // namespace f4m_1411a36f0

// @f4 0x1411a3740
// CombatBehaviorSearch::CombatBehaviorSearch   combatbehaviorsearch.h:85
namespace f4m_1411a3750 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

inline CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}

class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38F), fTargetTime(-3.402823466e+38F) {}
    float fStartTime;
    float fTargetTime;
};

class CombatBehaviorSearch : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearch(uint32_t auiPriority);

    NiPointer<CombatPath> spPath;
    AITimer CheckTimer;
};

// src: PC_PDB_2019 0x1411a3750
CombatBehaviorSearch::CombatBehaviorSearch(uint32_t auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace f4m_1411a3750

// @f4 0x1411a37c0
// CombatBehaviorSearch::CombatBehaviorSearch   combatbehaviorsearch.h:84
namespace f4m_1411a37d0 {
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};


Object* CombatBehaviorSearch_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0xff7fffff;
	apThis->uc = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_1411a37d0

// @f4 0x1411a37e0
// CombatBehaviorSearchAction::CombatBehaviorSearchAction   combatbehaviorsearch.h:74
namespace f4m_1411a37f0 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

// src: PC_PDB_2019 0x1411a37f0
CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}
}   // namespace f4m_1411a37f0

// @f4 0x1411a3850
// CombatBehaviorSearchAction::CombatBehaviorSearchAction   combatbehaviorsearch.h:73
namespace f4m_1411a3860 {
void* CombatBehaviorSearchAction_ctor(void* value)
{
    return value;
}
}   // namespace f4m_1411a3860

// @f4 0x1411a3860
// CombatBehaviorSearchCenter::CombatBehaviorSearchCenter   combatbehaviorsearch.h:149
namespace f4m_1411a3870 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void CombatController_ClearStance();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

class CombatBehaviorContextSearch {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchCenter(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3870
CombatBehaviorSearchCenter::CombatBehaviorSearchCenter(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace f4m_1411a3870

// @f4 0x1411a38d0
// CombatBehaviorSearchCenter::CombatBehaviorSearchCenter   combatbehaviorsearch.h:148
namespace f4m_1411a38e0 {
struct Pointer {
    void* ptr;
};

Pointer* CombatBehaviorSearchCenter_ctor_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1411a38e0

// @f4 0x1411a3920
// CombatBehaviorSearchLocation::CombatBehaviorSearchLocation   combatbehaviorsearch.h:122
namespace f4m_1411a3930 {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

struct FrameValue
{
    FrameValue(float v) : value(v) {}
    float value;
};

struct ScrapFrame
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    FrameValue value;             // 28
    unsigned int id;              // 2C
};

struct ScrapContext
{
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0A0;
    unsigned long long unk0A8;
    unsigned long long unk0B0;
    unsigned long long unk0B8;
    unsigned long long unk0C0;
    unsigned long long unk0C8;
    unsigned long long unk0D0;
    unsigned long long unk0D8;
    unsigned long long unk0E0;
    unsigned long long unk0E8;
    unsigned long long unk0F0;
    unsigned long long unk0F8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    ScrapStack* stack;            // 128
    unsigned int current;         // 130
};

__declspec(thread) extern ScrapContext* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

// A 3-float point with member-wise copy.
struct Point_1411a3930
{
    Point_1411a3930(const Point_1411a3930& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

extern Point_1411a3930 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1411a3930
template <class T>
struct NiPointer
{
    NiPointer() : object(0) {}
    T* object;
};

class CombatPath;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatAimController;
class Unknown1411a3930Object;

// src: PC_PDB_2019 0x1411a3930
struct AITimer
{
    AITimer() : start(-3.402823466e+38f), end(-3.402823466e+38f) {}
    float start;
    float end;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatSearchLocation
{
    CombatSearchLocation() : location(NiPoint3_ZERO), unk48(0), unk50(-3.402823466e+38f), unk58(0) {}
    Point_1411a3930 location;     // 30
    unsigned int unk3C;           // 3C
    NiPointer<Unknown1411a3930Object> unk40; // 40
    unsigned int unk48;           // 48
    unsigned int unk4C;           // 4C
    float unk50;                  // 50
    unsigned int unk54;           // 54
    unsigned int unk58;           // 58
    unsigned int unk5C;           // 5C
};

// src: PC_PDB_2019 0x1411a3930
struct BSPathingLocation
{
    BSPathingLocation();
    char unk00;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatBehaviorSearchAction
{
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        ScrapContext* context = CombatBehaviorController_pCurrentThread;
        unsigned int index = context->current;
        ScrapStack* stack = context->stack;
        ScrapFrame* frame = (ScrapFrame*)(stack->base + stack->entries[index].offset);
        frame->id = auiPriority;
        frame->value = FrameValue(AITimer_fTimer);
    }
};

// src: PC_PDB_2019 0x1411a3930
class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearchLocation(unsigned int auiPriority);

    NiPointer<CombatPath> spPath;                           // 00
    NiPointer<CombatCoverSearch> spCoverSearch;             // 08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 10
    NiPointer<CombatCoverLocation> spCoverLocation;         // 18
    NiPointer<CombatAimController> spAimController;         // 20
    AITimer CheckTimer;                                     // 28
    CombatSearchLocation SearchLocation;                    // 30
    BSPathingLocation SearchPathingLocation;                // 60
};

CombatBehaviorSearchLocation::CombatBehaviorSearchLocation(unsigned int auiPriority) : CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace f4m_1411a3930

// @f4 0x1411a3a00
// CombatBehaviorSearchLocation::CombatBehaviorSearchLocation   combatbehaviorsearch.h:121
namespace f4m_1411a3a10 {
extern "C" {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

struct SubPart_1411a3a10 {
    uint64_t unk00;           
};

struct InitTarget_1411a3a10 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint32_t unk28;           
    uint32_t unk2c;           
    float unk30;              
    float unk34;              
    float unk38;              
    uint64_t unk40;           
    uint32_t unk48;           
    uint32_t unk4c;           
    uint32_t unk50;           
    uint32_t unk54;           
    uint32_t unk58;           
    SubPart_1411a3a10 part;   
};

extern "C" void BSPathingLocation_ctor(SubPart_1411a3a10* part);

InitTarget_1411a3a10* CombatBehaviorSearchLocation_ctor(InitTarget_1411a3a10* target)
{
    target->unk28 = 0xff7fffff;
    target->unk2c = 0xff7fffff;
    memset(&target->unk00, 0, 0x28);
    target->unk30 = NiPoint3_ZERO;
    target->unk34 = DAT_145c08da4;
    __m128 third = _mm_load_ss(&DAT_145c08da8);
    target->unk40 = 0;
    _mm_store_ss(&target->unk38, third);
    target->unk48 = 0;
    target->unk50 = 0xff7fffff;
    target->unk58 = 0;
    BSPathingLocation_ctor(&target->part);
    return target;
}
}   // namespace f4m_1411a3a10

// @f4 0x1411a3ab0
// CombatBehaviorSearchWander::CombatBehaviorSearchWander   combatbehaviorsearch.h:104
namespace f4m_1411a3ac0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void CombatController_ClearStance();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

class CombatBehaviorContextSearch {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchWander : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchWander(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3ac0
CombatBehaviorSearchWander::CombatBehaviorSearchWander(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace f4m_1411a3ac0

// @f4 0x1411a3b20
// CombatBehaviorSearchWander::CombatBehaviorSearchWander   combatbehaviorsearch.h:103
namespace f4m_1411a3b30 {
struct Pointer {
    void* ptr;
};

Pointer* CombatBehaviorSearchWander_ctor_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1411a3b30

// @f4 0x1411a3b30
// CombatBehaviorTreeSearch::CombatBehaviorTreeSearch   combatbehaviorsearch.cpp:91
namespace f4m_1411a3b40 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const DAT_142d74e18[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Search": constructor of CombatBehaviorTreeSearch
CombatBehaviorTreeSearch* ConstructCombatBehaviorTreeSearch(CombatBehaviorTreeSearch* tree)
{
    CombatBehaviorTree_ctor(tree, "Search");
    tree->vtable = DAT_142d74e18;
    return tree;
}
}   // namespace f4m_1411a3b40

// @f4 0x1411a3c00
// CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch
namespace f4m_1411a3c10 {
uint64_t BSTArray_ctor_3(uint64_t, uint64_t);
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

uint64_t CombatPathingGoalPolicySearch_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value101;
    const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value221;
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value281;
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value361)->value);
    }
    BSTArray_ctor_3((arg1 + 0x18), (arg2 + 0x18));
    const uint32_t value651 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value651;
    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value711;
    const uint32_t value771 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value771;
    const uint32_t value831 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value831;
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value891;
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value951;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value1011;
    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    if (!(value1091 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1091)->value);
    }
    return arg1;
}
}   // namespace f4m_1411a3c10

// @f4 0x1411a3e20
// CombatSearchLockData::CombatSearchLockData   combatbehaviorsearch.cpp:344
namespace f4m_1411a3e30 {
uint64_t PathingLockData_ctor(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142d753c8[];

uint64_t CombatSearchLockData_ctor(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    PathingLockData_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d753c8);
    return arg1;
}
}   // namespace f4m_1411a3e30

// @f4 0x1411a3e50
// CombatSearchLockData::CombatSearchLockData   combatbehaviorsearch.cpp:343
namespace f4m_1411a3e60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d753c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatSearchLockData_ctor_2();
};
// Base class constructor.
void PathingLockData_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatSearchLockData_ctor_2()
{
    PathingLockData_ctor_2(this);
    vftable = DAT_142d753c8;
    return this;
}
}   // namespace f4m_1411a3e60

// @f4 0x1411a5190
// CombatPathingGoalPolicySearch::~CombatPathingGoalPolicySearch
namespace f4m_1411a51a0 {
struct OwnedObject;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void BSPathingLOSMap_dtor(void* object);
void BSTArrayBase_dtor(void* array);
void BSTArrayHeapAllocator_dtor(void* array);

struct RefCounted80_1411a51a0
{
    virtual void unk00(int flags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    long refCount;              
};

struct RefCounted70_1411a51a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    long refCount;              
};

struct ArrayHolder_1411a51a0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted80_1411a51a0* unk10;
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase arrayBase;            
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted70_1411a51a0* unk48;
};

void CombatPathingGoalPolicySearch_dtor(ArrayHolder_1411a51a0* holder)
{
    RefCounted70_1411a51a0* ref70 = holder->unk48;
    if (ref70 != 0)
    {
        if (_InterlockedDecrement(&ref70->refCount) == 0)
        {
            BSPathingLOSMap_dtor(ref70);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)ref70, 0);
        }
    }

    if (holder->allocator.data != 0)
    {
        holder->allocator.Deallocate();
        holder->arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&holder->arrayBase);
    BSTArrayHeapAllocator_dtor(&holder->allocator);

    RefCounted80_1411a51a0* ref80 = holder->unk10;
    if (ref80 != 0)
    {
        if (_InterlockedDecrement(&ref80->refCount) == 0)
            ref80->unk00(1);
    }
}
}   // namespace f4m_1411a51a0

// @f4 0x1411a5240
// CombatPathingGoalPolicySearchWander::~CombatPathingGoalPolicySearchWander
namespace f4m_1411a5250 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1411a5250 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
};

struct RefCounted_1411a5250 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct RefCounted2_1411a5250 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void CombatPathingGoalPolicySearchWander_dtor(Cls_1411a5250* self)
{
    void* rdi = self->unk28;
    if (rdi != nullptr) {
        RefCounted_1411a5250* rc = reinterpret_cast<RefCounted_1411a5250*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingLOSMap_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    void* rcx = self->unk10;
    if (rcx != nullptr) {
        RefCounted2_1411a5250* rc2 = reinterpret_cast<RefCounted2_1411a5250*>(rcx);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace f4m_1411a5250

// @f4 0x1411a52e0
// BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_1411a52f0 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_1411a52f0 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct Cls_1411a52f0 {
    RefCounted_1411a52f0* ptr;
};

extern "C" Cls_1411a52f0* BSTSmartPointer_op_assign(Cls_1411a52f0* self, Cls_1411a52f0* other)
{
    RefCounted_1411a52f0* rax = other->ptr;
    RefCounted_1411a52f0* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                BSPathingLOSMap_dtor(rdi);
                if (DAT_1438cce00 != 2U) {
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_1411a52f0

// @f4 0x1411a53e0
// CombatPathingGoalPolicySearchWander::operator=
namespace f4m_1411a53f0 {
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);

struct Cls_1411a53f0 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint8_t unk28[0x58];
};

struct RefCounted_1411a53f0 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" Cls_1411a53f0* CombatPathingGoalPolicySearchWander_op_assign(Cls_1411a53f0* self, Cls_1411a53f0* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1411a53f0*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1411a53f0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    BSTSmartPointer_op_assign(&self->unk28, &other->unk28);
    return self;
}
}   // namespace f4m_1411a53f0

// @f4 0x1411a8620
// CombatSearchLockData::`scalar deleting destructor'
namespace f4m_1411a8630 {
struct CombatSearchLockData;
struct MemoryManager;

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void PathingLockData_dtor(CombatSearchLockData* object);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: RTTI CombatSearchLockData; reasoned scalar deleting destructor name.
CombatSearchLockData* DeleteCombatSearchLockData(CombatSearchLockData* object,
                                               uint32_t flags) {
    PathingLockData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1411a8630

// @f4 0x1411ab370
// CombatBehaviorContextSearch::CheckForNewSearchLocation   combatbehaviorsearch.h:49
namespace f4m_1411ab380 {
extern NiPoint3 NiPoint3_ZERO;

class CombatSearchLocation
{
public:
    CombatSearchLocation() : kLocation(NiPoint3_ZERO), pData(0), iIndex(0), fScore(-3.402823466e+38F), iFlags(0) {}
    NiPoint3 kLocation;
    uint32_t pad0c;
    void* pData;
    uint32_t iIndex;
    uint32_t pad1c;
    float fScore;
    uint32_t pad24;
    uint32_t iFlags;
    uint32_t pad2c;
};

class CombatBehaviorContextSearch
{
public:
    bool CheckForNewSearchLocation();
    bool FindSearchLocation(CombatSearchLocation& arLocation);
};

// src: PC_PDB_2019 0x1411ab380
bool CombatBehaviorContextSearch::CheckForNewSearchLocation()
{
    CombatSearchLocation kLocation;
    return FindSearchLocation(kLocation);
}
}   // namespace f4m_1411ab380

// @f4 0x1411abdd0
// BSTDerivedCreator<CombatSearchLockData,BSPathingLockData>::Create   bstcreatefactory.h:110
namespace f4m_1411abde0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d753c8[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingLockData_ctor_2(Result1*);

Result1* BSTDerivedCreator_Create_2()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x48, 0, false));
	if (r1)
	{
	PathingLockData_ctor_2(r1);
	r1->pVtable = DAT_142d753c8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1411abde0

// @f4 0x1411addf0
// CombatBehaviorTreeNodeObject1<CombatBehaviorIdle,CombatBehaviorExpression<CombatBehaviorFunc2<float (__cdecl*)(Actor *,Actor *),CombatBehaviorTree::CombatBehaviorAttacker,CombatBehaviorTree::CombatBeh   combatbehaviortreenode.inl:107
namespace f4m_1411ade00 {
struct Object_1411ade00
{
    uint8_t* data;    
    uint32_t unk08;   
    uint32_t count;   
};

struct Context_1411ade00
{
    void* unk00;    
    void* unk08;    
    void* unk10;    
    void* unk18;    
    void* unk20;    
    double (*evaluator)(void* object, void* key);    
    uint8_t unk30;  
    uint8_t unk31;  
};

void CombatBehaviorStack_CheckBuffer(Object_1411ade00* buffer, uint32_t size);
void* CombatBehaviorTree_CombatBehaviorTarget_op_convert(uint8_t* field);
void* CombatBehaviorTree_CombatBehaviorAttacker_op_convert(uint8_t* field);
void CombatBehaviorIdle_ctor(uint8_t* dest, double value);

void CombatBehaviorTreeNodeObject1_Enter(Context_1411ade00* context, Object_1411ade00* buffer)
{
    uint32_t newCount = buffer->count + 8;
    CombatBehaviorStack_CheckBuffer(buffer, newCount);
    uint32_t oldCount = buffer->count;
    buffer->count = newCount;
    uint8_t* dest = buffer->data + oldCount;
    if (dest != 0)
    {
        void* key = CombatBehaviorTree_CombatBehaviorTarget_op_convert(&context->unk31);
        void* object = CombatBehaviorTree_CombatBehaviorAttacker_op_convert(&context->unk30);
        double result = context->evaluator(object, key);
        CombatBehaviorIdle_ctor(dest, result);
    }
}
}   // namespace f4m_1411ade00

// @f4 0x1411ae130
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1411ae140 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void CombatInventory_ForceEquipmentUpdate();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float AITimer_fTimer;
// The value of a game setting (1.5).  src: reasoned (.data, a setting's value at +8)
extern float DAT_143723b28;

// The context CombatBehaviorContextSearch behaviors run in.  src: RTTI
class CombatBehaviorContextSearch {
public:
    // Starts the search now, for the set time.  src: reasoned
    // Starts the timer now, for length seconds.  src: reasoned
    void StartTimer(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    void Enter() { StartTimer(DAT_143723b28); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t pad000[0x20];
    float startTime;
    float duration;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextSearch* context = object.Get<CombatBehaviorContextSearch>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1411ae140

// @f4 0x1411ae200
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1411ae210 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

    template <class T> T Pop()
    {
        uint32_t uiNewSize = uiSize - sizeof(T);
        T* pTop = (T*)(pDataBuffer + uiNewSize);
        T kResult = *pTop;
        uiSize -= sizeof(T);
        return kResult;
    }

    template <class T> void Deallocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        T* pObject = (T*)(pDataBuffer + (uiSize - uiObjectSize));
        pObject->~T();
        uiSize -= (uiObjectSize + 3) & ~3u;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };
};

class CombatState
{
public:
    uint8_t pad00[0x6d];
    bool bFleeing;
};

class CombatController
{
public:
    void CombatController_ClearStance(); // CombatController::ClearStance (pack callee_names)

    uint8_t pad00[0x48];
    CombatState* pState;
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    uint8_t pad28[0x100];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    uint8_t pad138[0x20];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct SingletonArray_1411b5f90
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_1411b5f90* GetSingletonArray_1411b5f90();

class CombatBehaviorContextSearch
{
public:
    ~CombatBehaviorContextSearch();

    static uint32_t GetStackSize() { return ((GetSingletonArray_1411b5f90()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextSearch); }

    void Exit()
    {
        CombatBehaviorController_pCurrentThread->pController->pCombatController->CombatController_ClearStance();
    }

    uint8_t pad00[0x30];
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr kPrevious = apThread->Stack.Pop<CombatBehaviorStack::ObjectPtr>();
    apThread->GetCurrentObject().Get<T>()->Exit();
    apThread->Stack.Deallocate<T>();
    apThread->ContextPtr = kPrevious;
}

// src: PC_PDB_2019 0x1411ae210
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>;
}   // namespace f4m_1411ae210

// @f4 0x1411ae370
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411ae380 {
class CombatController;
struct CombatBehaviorContext {
    unsigned char behaviorData[0x68];
    CombatController* controller;
};

struct CombatBehaviorThread {
    unsigned char* stack;
    unsigned int capacity;
    unsigned int size;
    unsigned char executionState[0x148];
    CombatBehaviorContext* context;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern void CombatController_ClearStance(CombatController*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
};

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;

public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

struct CombatBehaviorSearchInvestigateFromCover {
    CombatBehaviorTreeNode* node;
    NiRefObject* object;
    ~CombatBehaviorSearchInvestigateFromCover() {
        if (object)
            object->DecRefCount();
    }
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae380
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->context->controller);
    CombatBehaviorSearchInvestigateFromCover* frame = reinterpret_cast<CombatBehaviorSearchInvestigateFromCover*>(
        apThread->stack + (apThread->size - static_cast<unsigned int>(sizeof(CombatBehaviorSearchInvestigateFromCover))));
    frame->~CombatBehaviorSearchInvestigateFromCover();
    apThread->size -= sizeof(CombatBehaviorSearchInvestigateFromCover);
}
}   // namespace f4m_1411ae380

// @f4 0x1411ae400
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411ae410 {
class CombatController;
struct CombatBehaviorContext {
    unsigned char behaviorData[0x68];
    CombatController* controller;
};

struct CombatBehaviorThread {
    unsigned char* stack;
    unsigned int capacity;
    unsigned int size;
    unsigned char executionState[0x110];
    unsigned int currentFrame;
    unsigned char frameState[0x34];
    CombatBehaviorContext* context;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern void CombatController_ClearStance(CombatController*);

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;

public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

class CombatCoverLocation;
struct CombatBehaviorSearchTakeCover {
    CombatCoverLocation* cover;
    unsigned char state[0x28];
};
extern void CombatPath_Fail(CombatCoverLocation*);
extern void CombatBehaviorSearchTakeCover_dtor(CombatBehaviorSearchTakeCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae410
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatBehaviorSearchTakeCover* current = reinterpret_cast<CombatBehaviorSearchTakeCover*>(apThread->stack + apThread->currentFrame);
    if (current->cover)
        CombatPath_Fail(current->cover);
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->context->controller);
    CombatBehaviorSearchTakeCover* frame = reinterpret_cast<CombatBehaviorSearchTakeCover*>(
        apThread->stack + (apThread->size - static_cast<unsigned int>(sizeof(CombatBehaviorSearchTakeCover))));
    CombatBehaviorSearchTakeCover_dtor(frame);
    apThread->size -= sizeof(CombatBehaviorSearchTakeCover);
}
}   // namespace f4m_1411ae410

// @f4 0x1411ae5a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411ae5b0 {
struct Handler_1411ae5b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411ae5b0 {
    char unk00[0x170];
    Handler_1411ae5b0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch(ComponentState_1411ae5b0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace f4m_1411ae5b0

// @f4 0x1411ae5e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411ae5f0 {
struct Handler_1411ae5f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411ae5f0 {
    char unk00[0x170];
    Handler_1411ae5f0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_2(ComponentState_1411ae5f0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace f4m_1411ae5f0

// @f4 0x1411ae6e0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::FinishedBuilding   combatpathingrequestgeneric.inl:50
namespace f4m_1411ae6f0 {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void CombatPathingRequest_FinishedBuilding();
void CombatCoverSearch_FinishedPath(unsigned __int64);

void CombatPathingRequestGeneric_FinishedBuilding(Object* apThis)
{
	CombatPathingRequest_FinishedBuilding();
	CombatCoverSearch_FinishedPath(apThis->u170);
}
}   // namespace f4m_1411ae6f0

// @f4 0x1411afa90
// CombatSearchLockData::GetClassType   combatbehaviorsearch.cpp:349
namespace f4m_1411afaa0 {
extern unsigned int DAT_145ada054;
extern unsigned int DAT_145ada050;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static)
unsigned int GetTypeCRC_CombatSearchLockData()
{
    if (!(DAT_145ada054 & 1))
    {
        DAT_145ada054 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatSearchLockData", 0, 0);
        DAT_145ada050 = crc;
    }
    return DAT_145ada050;
}
}   // namespace f4m_1411afaa0

// @f4 0x1411afb80
// CombatPathingGoalPolicySearch::GetGoalLocation   combatbehaviorsearch.cpp:226
namespace f4m_1411afb90 {
// Three floats copied as a block.
struct FUN_1411afb90_Point
{
    uint32_t x, y, z; // float bits
};

// Reasoned: copies the point at 0x3c out; returns true.
struct FUN_1411afb90_Object
{
    bool CombatPathingGoalPolicySearch_GetGoalLocation(FUN_1411afb90_Point* out) const;

    uint8_t             unk00[0x3c];
    FUN_1411afb90_Point point; // 0x3c
};

bool FUN_1411afb90_Object::CombatPathingGoalPolicySearch_GetGoalLocation(FUN_1411afb90_Point* out) const
{
    *out = point;
    return true;
}
}   // namespace f4m_1411afb90

// @f4 0x1411affb0
// BSNavmesh::GetNeighborCount   bsnavmesh.inl:75
namespace f4m_1411affc0 {
struct Entry_1411affc0
{
    char pad00[6];
    uint16_t slots[3];      // 0x06
    char pad0c[12];
};

struct Table_1411affc0
{
    char pad00[0x28];
    Entry_1411affc0* entries;   // 0x28

    uint32_t BSNavmesh_GetNeighborCount(uint16_t index);
};

uint32_t Table_1411affc0::BSNavmesh_GetNeighborCount(uint16_t index)
{
    uint8_t count = 0;
    const uint16_t* p = entries[index].slots;
    for (uint64_t n = 3; n != 0; --n, ++p)
        if (*p != 0xffff) ++count;
    return count;
}
}   // namespace f4m_1411affc0

// @f4 0x1411b3920
// CombatSearchLockData::GetType   combatbehaviorsearch.cpp:348
namespace f4m_1411b3930 {
extern unsigned int DAT_145ada054;
extern unsigned int DAT_145ada050;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatSearchLockData type object's CRC getter (it does not use the object).
struct CombatSearchLockData_1411b3930 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatSearchLockData_1411b3930::GetTypeCRC() const
{
    if (!(DAT_145ada054 & 1))
    {
        DAT_145ada054 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatSearchLockData", 0, 0);
        DAT_145ada050 = crc;
    }
    return DAT_145ada050;
}
}   // namespace f4m_1411b3930

// @f4 0x1411b4310
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411b4320 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);
extern "C" void AITimer_LoadGame(void* self, void* other);

struct Cls_14115b1c0 {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115b1c0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame(Cls_14115b1c0* self, void* a2, void* a3)
{
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a2) + 0xc);
    void* rdi = a2;
    void* rsi = a3;
    ebx += 0x10;
    CombatBehaviorStack_CheckBuffer(rdi, ebx);
    uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0xc) = ebx;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffffU;
    }
    uint32_t ebx2 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x120);
    void* rbx = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(rdi)) + ebx2;
    void* rax = CombatObjectT_Load(rsi);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115b1c0*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115b1c0*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
    AITimer_LoadGame(reinterpret_cast<uint8_t*>(rbx) + 8, rsi);
}
}   // namespace f4m_1411b4320

// @f4 0x1411b43b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411b43c0 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_1411b43c0

// @f4 0x1411b4430
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411b4440 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>, virtual slot 7)
struct Range_1411b4440
{
    float lo;
    float hi;
    Range_1411b4440() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
};

struct SearchState_1411b4440
{
    void* first;
    int32_t count;
    Range_1411b4440 range;
    uint32_t pad;
    SearchState_1411b4440() throw() : first(0), count(0) {}
};

class Counted_1411b4440
{
public:
    virtual void Slot0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct BehaviorStack_1411b4440
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

struct Frame_1411b4440
{
    Counted_1411b4440* target;      // 0x00
    uint32_t a;                     // 0x08
    char next[4];                   // 0x0C
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack_1411b4440* stack, uint32_t size);
Counted_1411b4440* CombatObjectT_Load(void* argument);
void AITimer_LoadGame(void* next, void* argument);
void BGSLoadGameBuffer_LoadFormID(void* argument, void* next);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* node, BehaviorStack_1411b4440* stack, void* argument)
{
    uint32_t top = stack->top + sizeof(SearchState_1411b4440);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) SearchState_1411b4440;
    Frame_1411b4440* frame = (Frame_1411b4440*)(stack->data + stack->frame);
    Counted_1411b4440* object = CombatObjectT_Load(argument);
    Counted_1411b4440* old = frame->target;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        frame->target = object;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
    AITimer_LoadGame(frame->next, argument);
    BGSLoadGameBuffer_LoadFormID(argument, &frame->a);
}
}   // namespace f4m_1411b4440

// @f4 0x1411b44e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411b44f0 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1411b44f0_8a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);

extern float DAT_142c5fdb0;

struct ObservedLayout2 {
    uint64_t field0;
    uint8_t unknown8[4];
    uint32_t fieldc;
    uint8_t unknown10[272];
    uint32_t field120;
};

uint64_t CombatBehaviorTreeNodeObjectBase_LoadGame_4(uint64_t arg1, ObservedLayout2* typed2, uint64_t arg3)
{
    const uint32_t value151 = typed2->fieldc;
    CombatBehaviorStack_CheckBuffer(reinterpret_cast<uintptr_t>(typed2), (value151 + 16));
    const uint32_t value371 = typed2->fieldc;
    typed2->fieldc = (value151 + 16);
    const uint64_t value451 = typed2->field0;
    if (!((static_cast<uint64_t>(value371) + value451) == 0)) {
        const float value501 = DAT_142c5fdb0;
        CombatBehaviorIdle_ctor((static_cast<uint64_t>(value371) + value451), value501);
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value371) + value451) + 0x8) = 0;
    }
    const uint32_t value741 = typed2->field120;
    const uint64_t value831 = typed2->field0;
    CombatBehaviorIdle_LoadGame((static_cast<uint64_t>(value741) + value831), arg3);
    const uint64_t callResult971 = CombatObjectT_Load(arg3);
    const uint64_t value1021 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value741) + value831) + 0x8);
    if (!(value1021 == callResult971)) {
        if (!(callResult971 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult971)->value);
        }
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value741) + value831) + 0x8) = callResult971;
        if (!(value1021 == 0)) {
            const uint32_t atomicValue1291 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1021)->value));
            if (!(atomicValue1291 != 0)) {
                const uint64_t value1351 = *reinterpret_cast<const uint64_t*>(value1021);
                const uint64_t callResult1381 = reinterpret_cast<DispatchInterface1411b44f0_8a*>(value1021)->Invoke();
                return callResult1381;
            } else {
                return callResult971;
            }
        } else {
            return callResult971;
        }
    } else {
        return callResult971;
    }
}
}   // namespace f4m_1411b44f0

// @f4 0x1411b4660
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411b4670 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load(void* self);

struct Cls_14115e580 {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted_14115e580 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_6(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14115e580*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_14115e580*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace f4m_1411b4670

// @f4 0x1411b48c0
// CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_1411b48d0 {
struct LoadBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read data
};

struct Member08
{
	void CombatPathingGoalPolicyFindCover_LoadGame(LoadBuffer* a_buffer);
};

struct Member48
{
	void CombatPathingSearchPolicyStandard_LoadGame(LoadBuffer* a_buffer);
};

struct SavedBlock
{
	void Load(LoadBuffer* a_buffer)
	{
		unk00.CombatPathingGoalPolicyFindCover_LoadGame(a_buffer);
		a_buffer->BGSLoadGameBuffer_LoadDataEndian(&unk38, 4, 4);
	}

	Member08 unk00;  // 00
	uint8_t  unk01[0x37];
	uint32_t unk38;  // 38
	uint32_t pad3C;  // 3C
};

class SavedState
{
public:
	void CombatPathRequest_LoadGame(LoadBuffer* a_buffer);
	void CombatPathRequestGeneric_LoadGame(LoadBuffer* a_buffer);

	uint64_t   unk00;  // 00
	SavedBlock block;  // 08
	Member48   unk48;  // 48
};

void SavedState::CombatPathRequestGeneric_LoadGame(LoadBuffer* a_buffer)
{
	CombatPathRequest_LoadGame(a_buffer);
	block.Load(a_buffer);
	unk48.CombatPathingSearchPolicyStandard_LoadGame(a_buffer);
}
}   // namespace f4m_1411b48d0

// @f4 0x1411b4960
// CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_1411b4970 {
extern "C" void CombatPathRequest_LoadGame_3(void* self);
extern "C" void BGSLoadGameBuffer_LoadFormID_2(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t a, uint32_t b);
extern "C" void CombatPathingSearchPolicyStandard_LoadGame(void* self, void* src);

struct Cls_1411b4970 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint8_t unk20[0x18];
    uint8_t unk38[0x08];
};

extern "C" void CombatPathRequestGeneric_LoadGame_3(Cls_1411b4970* self, void* src)
{
    CombatPathRequest_LoadGame_3(self);
    BGSLoadGameBuffer_LoadFormID_2(src, self->unk10);
    BGSLoadGameBuffer_LoadDataEndian(src, self->unk20, 12, 4);
    CombatPathingSearchPolicyStandard_LoadGame(self->unk38, src);
}
}   // namespace f4m_1411b4970

// @f4 0x1411b49b0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411b49c0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyInvestigateLocation)
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fInvestigateRadius, sizeof(fInvestigateRadius), sizeof(fInvestigateRadius));
    }

    uint8_t pad10[0x28];
    float fInvestigateRadius;    // 38 (reasoned name)
    uint8_t pad3c[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b49c0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_1411b49c0

// @f4 0x1411b4cd0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411b4ce0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        apLoadGameBuffer->LoadDataEndian(&WanderLocation, sizeof(WanderLocation), sizeof(float));
    }

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b4ce0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411b4ce0

// @f4 0x1411b4e60
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411b4e70 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyInvestigateLocation)
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fInvestigateRadius, sizeof(fInvestigateRadius), sizeof(fInvestigateRadius));
    }

    uint8_t pad10[0x28];
    float fInvestigateRadius;    // 38 (reasoned name)
    uint8_t pad3c[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b4e70
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_1411b4e70

// @f4 0x1411b5180
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411b5190 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        apLoadGameBuffer->LoadDataEndian(&WanderLocation, sizeof(WanderLocation), sizeof(float));
    }

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b5190
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411b5190

// @f4 0x1411b5310
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411b5320 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyInvestigateLocation)
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fInvestigateRadius, sizeof(fInvestigateRadius), sizeof(fInvestigateRadius));
    }

    uint8_t pad10[0x28];
    float fInvestigateRadius;    // 38 (reasoned name)
    uint8_t pad3c[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b5320
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_1411b5320

// @f4 0x1411b5620
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411b5630 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        apLoadGameBuffer->LoadDataEndian(&WanderLocation, sizeof(WanderLocation), sizeof(float));
    }

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b5630
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411b5630

// @f4 0x1411b57b0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411b57c0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: symbol map (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad08[0x8];
};

// src: symbol map (CombatPathingGoalPolicyInvestigateLocation)
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fInvestigateRadius, sizeof(fInvestigateRadius), sizeof(fInvestigateRadius));
    }

    uint8_t pad10[0x28];
    float fInvestigateRadius;    // 38 (reasoned name)
    uint8_t pad3c[0x4];
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationLocation)
class CombatPathDestinationLocation
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b57c0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_1411b57c0

// @f4 0x1411b5ac0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_1411b5ad0 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* DAT_145a5c770;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        apLoadGameBuffer->LoadDataEndian(&WanderLocation, sizeof(WanderLocation), sizeof(float));
    }

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411b5ad0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        DAT_145a5c770->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_1411b5ad0

// @f4 0x1411b5c40
// CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_1411b5c50 {
// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown1411b5c50HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown1411b5c50SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown1411b5c50SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown1411b5c50HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};
class BGSSaveGameBuffer;
class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// Goal policy: investigate a location.  src: PC_PDB_2019 CombatPathingGoalPolicyInvestigateLocation
class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fLOSDistance, sizeof(fLOSDistance), sizeof(fLOSDistance));
    }

    CombatPathingGoalPolicyLocation GoalLocation;
    float fLOSDistance;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1411b5c50
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1411b5c50

// @f4 0x1411b5ce0
// CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_1411b5cf0 {
extern "C" void CombatPathingRequest_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadFormID_2(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t a, uint32_t b);
extern "C" void CombatPathingSearchPolicyStandard_LoadGame(void* self, void* src);

struct Cls_1411b5cf0 {
    uint8_t unk00[0x170];
    uint8_t unk170[0x10];
    uint8_t unk180[0x18];
    uint8_t unk198[0x8];
};

extern "C" void CombatPathingRequestGeneric_LoadGame_2(Cls_1411b5cf0* self, void* src)
{
    CombatPathingRequest_LoadGame(self);
    BGSLoadGameBuffer_LoadFormID_2(src, self->unk170);
    BGSLoadGameBuffer_LoadDataEndian(src, self->unk180, 12, 4);
    CombatPathingSearchPolicyStandard_LoadGame(self->unk198, src);
}
}   // namespace f4m_1411b5cf0

// @f4 0x1411b5d40
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_1411b5d50 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_1411b5d50

// @f4 0x1411b6710
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411b6720 {
struct SaveBuffer
{
	void CombatObjectT_Save(void* a_value);
};

struct SearchState
{
	void AITimer_SaveGame(SaveBuffer* a_buffer);  // save
};

struct SearchNodeData
{
	void*       target;  // 00
	SearchState state;   // 08
};

struct BehaviorContext
{
	uint8_t* stack;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint32_t frame;  // 120
};

// src: RTTI owner (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>, virtual function slot 6) - saves node data
class CombatBehaviorTreeNodeSearch
{
public:
	void CombatBehaviorTreeNodeObjectBase_SaveGame(BehaviorContext* a_context, SaveBuffer* a_buffer);
};

void CombatBehaviorTreeNodeSearch::CombatBehaviorTreeNodeObjectBase_SaveGame(BehaviorContext* a_context, SaveBuffer* a_buffer)
{
	SearchNodeData* data = reinterpret_cast<SearchNodeData*>(a_context->stack + a_context->frame);
	a_buffer->CombatObjectT_Save(data->target);
	data->state.AITimer_SaveGame(a_buffer);
}
}   // namespace f4m_1411b6720

// @f4 0x1411b6750
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411b6760 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_1411b6760

// @f4 0x1411b6790
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411b67a0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class CombatBehaviorIdle {
public:
    // CombatBehaviorIdle::SaveGame  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorIdle_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorSearchInvestigateFromCover {
public:
    CombatBehaviorIdle combatBehaviorIdle00;
    CombatObject* combatObject08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorSearchInvestigateFromCover's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorSearchInvestigateFromCover* object = thread->GetObject<CombatBehaviorSearchInvestigateFromCover>();
    object->combatBehaviorIdle00.CombatBehaviorIdle_SaveGame(buffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject08);
}
}   // namespace f4m_1411b67a0

// @f4 0x1411b67f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411b6800 {
struct SaveContext;
struct SaveStream;
struct SavedObject;

struct SavedObjectRecord
{
    SavedObject* object;
    SavedObject* parent;
    SavedObject* owner;
    SavedObject* target;
    SavedObject* attachment;
    float angle;
};

struct SaveRecordLocation
{
    uint32_t offset;
};

struct RecordStorage
{
    uint8_t* data;

    const SavedObjectRecord& Record() const
    {
        const SaveRecordLocation& location =
            *reinterpret_cast<const SaveRecordLocation*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
        return *reinterpret_cast<const SavedObjectRecord*>(data + location.offset);
    }
};

void CombatObjectT_Save(SaveStream* stream, SavedObject* object);
void AITimer_SaveGame(const float* angle, SaveStream* stream);

void CombatBehaviorTreeNodeObjectBase_SaveGame_5(SaveContext* context, const RecordStorage& storage, SaveStream* stream)
{
    const SavedObjectRecord& record = storage.Record();
    CombatObjectT_Save(stream, record.object);
    CombatObjectT_Save(stream, record.parent);
    CombatObjectT_Save(stream, record.owner);
    CombatObjectT_Save(stream, record.target);
    CombatObjectT_Save(stream, record.attachment);
    AITimer_SaveGame(&record.angle, stream);
}
}   // namespace f4m_1411b6800

// @f4 0x1411b6860
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411b6870 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_6(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_1411b6870

// @f4 0x1411b7560
// CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_1411b7570 {
// Save-game buffer used by the combat pathing request. // src: PDB 1.10.155
struct BGSSaveGameBuffer {
    void* vtable;              // +0x00
    char* pBuffer;             // +0x08
    unsigned int iBufferSize;  // +0x10
    unsigned int iBufferPosition; // +0x14
};

extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int auiRequiredSize); // BGSSaveGameBuffer::ExpandBuffer  // src: PDB 1.10.155
void CombatPathingGoalPolicyFindCover_SaveGame(void* apGoalData, BGSSaveGameBuffer* apSaveGameBuffer); // CombatPathingGoalPolicyFindCover::SaveGame  // src: PDB 1.10.155
void CombatPathingRequest_SaveGame(void* apThis, BGSSaveGameBuffer* apSaveGameBuffer); // CombatPathingRequest::SaveGame  // src: PDB 1.10.155
void CombatPathingSearchPolicyStandard_SaveGame(void* apSearchData, BGSSaveGameBuffer* apSaveGameBuffer); // CombatPathingSearchPolicyStandard::SaveGame  // src: PDB 1.10.155
}

// Layout of the combat pathing request used here. // src: PDB 1.10.155
struct CombatPathingRequestGeneric {
    char pad0[0x168];
    void* GoalData;           // +0x168
    char pad1[0x30];
    float fLOSDistance;       // +0x1a0
    char pad2[4];
    void* SearchData;         // +0x1a8
};

struct BufferPosition {
    unsigned int value;
    operator unsigned int() const { return value; }
};

// CombatPathingRequestGeneric<...>::SaveGame  // src: PDB 1.10.155
void __fastcall CombatPathingRequestGeneric_SaveGame(CombatPathingRequestGeneric* apThis, BGSSaveGameBuffer* apSaveGameBuffer)
{
    CombatPathingRequest_SaveGame(apThis, apSaveGameBuffer);
    CombatPathingGoalPolicyFindCover_SaveGame(&apThis->GoalData, apSaveGameBuffer);
    float fLOSDistance = apThis->fLOSDistance;
    BufferPosition newPosition = { apSaveGameBuffer->iBufferPosition + 4u };
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *(float*)(apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fLOSDistance;
    apSaveGameBuffer->iBufferPosition = newPosition;
    CombatPathingSearchPolicyStandard_SaveGame(&apThis->SearchData, apSaveGameBuffer);
}
}   // namespace f4m_1411b7570

// @f4 0x1411b7720
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411b7730 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7730
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411b7730

// @f4 0x1411b79f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411b7a00 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7a00
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411b7a00

// @f4 0x1411b7cc0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411b7cd0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x3c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7cd0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b7cd0

// @f4 0x1411b7f70
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411b7f80 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x3c];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b7f80
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b7f80

// @f4 0x1411b8220
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411b8230 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b8230
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b8230

// @f4 0x1411b8390
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411b83a0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicySearchWander {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411b83a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b83a0

// @f4 0x1411b8c10
// CombatPathingGoalPolicyInvestigateLocation::SetData   combatbehaviorsearch.cpp:655
namespace f4m_1411b8c20 {
struct FUN_1411b8c20_Ref {
    void* vtable;
    long refCount;
};

struct FUN_1411b8c20_Obj {
    uint64_t unk00;
    FUN_1411b8c20_Ref* ref;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float unk38;
};

extern "C" void CombatPathingGoalPolicyInvestigateLocation_SetData(FUN_1411b8c20_Obj* self, FUN_1411b8c20_Ref* ref, float value)
{
    FUN_1411b8c20_Ref* old = self->ref;
    if (old != ref) {
        if (ref != nullptr) {
            _InterlockedIncrement(&ref->refCount);
        }
        self->ref = ref;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(FUN_1411b8c20_Ref*)>(vtbl[1])(old);
            }
        }
    }
    self->unk38 = value;
}
}   // namespace f4m_1411b8c20

// @f4 0x1411b8d30
// CombatBehaviorSearchAction::SetSearchPriority   combatbehaviorsearch.h:77
namespace f4m_1411b8d40 {
struct CombatSearchOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct CombatSearchOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    CombatSearchOffsetEntry* entries;
};

struct CombatSearchContext
{
    char unk000[0x128];
    CombatSearchOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) CombatSearchContext* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;

struct CombatBehaviorContextSearch
{
    char unk000[1];
};

class CombatBehaviorSearchAction : public CombatBehaviorContextSearch
{
public:
    void SetSearchPriority(unsigned int auiPriority);
};

// src: PC_PDB_2019 0x1411b8d40
void CombatBehaviorSearchAction::SetSearchPriority(unsigned int auiPriority)
{
    CombatSearchContext* context = CombatBehaviorController_pCurrentThread;
    CombatSearchOffsetTable* table = context->table;
    uint64_t index = context->index;
    CombatSearchOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (CombatSearchOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    char* entry = table->base + entries[(uint32_t)index].offset;
    *(uint32_t*)(entry + 0x2c) = auiPriority;
    float value = AITimer_fTimer;
    *(uint32_t*)(entry + 0x28) = *(uint32_t*)&value;
}
}   // namespace f4m_1411b8d40

// @f4 0x1411b8db0
// CombatPathingGoalPolicyInvestigateLocation::Setup   combatbehaviorsearch.cpp:657
namespace f4m_1411b8dc0 {
uint64_t CombatCoverSearch_SetRequest(uint64_t, uint64_t);
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

void CombatPathingGoalPolicyInvestigateLocation_Setup(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    CombatCoverSearch_SetRequest(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(arg1 + 0x10, value7);
    return;
}
}   // namespace f4m_1411b8dc0

// @f4 0x1411b9490
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::StartSearch   combatpathbuilder.inl:361
namespace f4m_1411b94a0 {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
class AttachChecker {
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
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    AttachChecker* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace f4m_1411b94a0

// @f4 0x1411b94f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::StartSearch   combatpathbuilder.inl:361
namespace f4m_1411b9500 {
struct Owner_1411b9500;

struct Source_1411b9500
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual bool Provide(Owner_1411b9500* owner);   // 0x48
};

struct Owner_1411b9500
{
    char pad000[0x118];
    void* current;               // 0x118
    char pad120[0x170 - 0x120];
    Source_1411b9500* source;    // 0x170
    char pad178[0x1d8 - 0x178];
    void* target;                // 0x1d8

    bool CombatNavmeshSearchT_StartSearch_2();
};

void CombatCoverSearch_StartedSearch(void* target);

bool Owner_1411b9500::CombatNavmeshSearchT_StartSearch_2()
{
    bool result = current != 0;
    if (!result && source->Provide(this))
    {
        CombatCoverSearch_StartedSearch(target);
        result = true;
    }
    return result;
}
}   // namespace f4m_1411b9500

// @f4 0x142abf580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abf590 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abf590

// @f4 0x142abf590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abf5a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abf5a0

// @f4 0x142abf630
// `dynamic initializer for 'SearchTree''   combatbehaviorsearch.cpp:143
namespace f4m_142abf640 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeSearch SearchTree_f;
// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const DAT_142d74e18[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_SearchTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "Search": dynamic initializer of the global CombatBehaviorTreeSearch
void InitCombatBehaviorTreeSearch()
{
    CombatBehaviorTree_ctor(&SearchTree_f, "Search");
    SearchTree_f.vtable = DAT_142d74e18;
    atexit_f(destroy_SearchTree);
}
}   // namespace f4m_142abf640

// @f4 0x142abf670
// `dynamic initializer for 'autoRegisterCombatPathingRequestInvestigateLocation''   combatbehaviorsearch.cpp:672
namespace f4m_142abf680 {
extern "C" int CombatPathingRequestGeneric_GetClassType();
extern "C" void AutoRegisterSmartPtrDerivedPathingType_ctor(void *obj, int typeId);
extern "C" void AutoRegisterPathBuilderFactory_ctor(void *obj, int typeId);
extern "C" void AutoRegisterCombatPathingRequestGenericPath_ctor(void *obj);
extern "C" void atexit_f(void *obj);

extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_f;
extern "C" void *DAT_145ad9fe8;
extern "C" void *DAT_145ad9ff0;
extern "C" void *DAT_145ad9ff8;
extern "C" void *DAT_145ada000;
extern "C" void *DAT_145ada008;

extern "C" char DAT_142d75bc8;
extern "C" char DAT_142d75be8;
extern "C" char DAT_142d75c00;
extern "C" char DAT_142d75c20;
extern "C" char DAT_142d75c40;
extern "C" char DAT_142d75c60;
extern "C" char destroy_autoRegisterCombatPathingRequestInvestigateLocation;

// src: reasoned name - static initializer that registers the investigate-location combat pathing request types.
void InitInvestigateLocationPathingRegistrations()
{
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathingRequestInvestigateLocation_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ad9fe8, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ad9ff0);

    autoRegisterCombatPathingRequestInvestigateLocation_f = &DAT_142d75bc8;
    DAT_145ad9fe8 = &DAT_142d75be8;
    DAT_145ad9ff0 = &DAT_142d75c00;
    DAT_145ad9ff8 = &DAT_142d75c20;
    DAT_145ada000 = &DAT_142d75c40;
    DAT_145ada008 = &DAT_142d75c60;

    atexit_f(&destroy_autoRegisterCombatPathingRequestInvestigateLocation);
}
}   // namespace f4m_142abf680

// @f4 0x142abf710
// `dynamic initializer for 'autoRegisterCombatPathingRequestSearch''   combatbehaviorsearch.cpp:247
namespace f4m_142abf720 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_2(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_2(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_2(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestSearch();

extern StaticSlot autoRegisterCombatPathingRequestSearch_f;
extern StaticSlot DAT_145ad9f80;
extern StaticSlot DAT_145ad9f88;
extern StaticSlot DAT_145ad9f90;
extern StaticSlot DAT_145ad9f98;
extern StaticSlot DAT_145ad9fa0;
extern char DAT_142d75308;
extern char DAT_142d75328;
extern char DAT_142d75340;
extern char DAT_142d75360;
extern char DAT_142d75380;
extern char DAT_142d753a0;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestSearch() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_2(&autoRegisterCombatPathingRequestSearch_f, CombatPathingRequestGeneric_GetClassType_2());
    AutoRegisterPathBuilderFactory_ctor_2(&DAT_145ad9f80, CombatPathingRequestGeneric_GetClassType_2());
    AutoRegisterCombatPathingRequestGenericPath_ctor_2(&DAT_145ad9f88);
    autoRegisterCombatPathingRequestSearch_f.vtable = &DAT_142d75308;
    DAT_145ad9f80.vtable = &DAT_142d75328;
    DAT_145ad9f88.vtable = &DAT_142d75340;
    DAT_145ad9f90.vtable = &DAT_142d75360;
    DAT_145ad9f98.vtable = &DAT_142d75380;
    DAT_145ad9fa0.vtable = &DAT_142d753a0;
    atexit_f(destroy_autoRegisterCombatPathingRequestSearch);
}
}   // namespace f4m_142abf720

// @f4 0x142abf7b0
// `dynamic initializer for 'autoRegisterCombatPathingRequestSearchWander''   combatbehaviorsearch.cpp:517
namespace f4m_142abf7c0 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_3();
void AutoRegisterSmartPtrDerivedPathingType_ctor_3(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_3(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_3(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestSearchWander();

extern StaticSlot autoRegisterCombatPathingRequestSearchWander_f;
extern StaticSlot DAT_145ad9fb8;
extern StaticSlot DAT_145ad9fc0;
extern StaticSlot DAT_145ad9fc8;
extern StaticSlot DAT_145ad9fd0;
extern StaticSlot DAT_145ad9fd8;
extern char DAT_142d757c8;
extern char DAT_142d757e8;
extern char DAT_142d75800;
extern char DAT_142d75820;
extern char DAT_142d75840;
extern char DAT_142d75860;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestSearchWander() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_3(&autoRegisterCombatPathingRequestSearchWander_f, CombatPathingRequestGeneric_GetClassType_3());
    AutoRegisterPathBuilderFactory_ctor_3(&DAT_145ad9fb8, CombatPathingRequestGeneric_GetClassType_3());
    AutoRegisterCombatPathingRequestGenericPath_ctor_3(&DAT_145ad9fc0);
    autoRegisterCombatPathingRequestSearchWander_f.vtable = &DAT_142d757c8;
    DAT_145ad9fb8.vtable = &DAT_142d757e8;
    DAT_145ad9fc0.vtable = &DAT_142d75800;
    DAT_145ad9fc8.vtable = &DAT_142d75820;
    DAT_145ad9fd0.vtable = &DAT_142d75840;
    DAT_145ad9fd8.vtable = &DAT_142d75860;
    atexit_f(destroy_autoRegisterCombatPathingRequestSearchWander);
}
}   // namespace f4m_142abf7c0

// @f4 0x142abf850
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abf860 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abf860

// @f4 0x142abf8d0
// `dynamic initializer for 'registerCombatSearchLockData''   combatbehaviorsearch.cpp:353
namespace f4m_142abf8e0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint32_t value, uint32_t seed);
}

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_145ada054;
extern uint32_t DAT_145ada050;
extern void* registerCombatSearchLockData_f;
extern const void* DAT_142d75448;
extern const void* DAT_142d75468;
void destroy_registerCombatSearchLockData();
int atexit(void (*func)(void));
uint32_t BSCRC32_GenerateCRC(uint32_t& outCrc, const char* str, int caseMode, uint32_t seed);
BSTFactoryManager& BSTSingletonImplicit_QInstance_4();
bool BSTScatterTableKernel_SetAt_4(BSTScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_4(BSTScatterTable* table);
}

static inline uint32_t HashUInt32(uint32_t val) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, val, 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash = HashUInt32(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}

// Dynamic initializer for AutoRegisterCreator<CombatSearchLockData>.
// src: PC_PDB_2019 0x142abf8e0
int InitCombatSearchLockDataCreator_142abf8e0() {
    {
        uint32_t key;
        if ((DAT_145ada054 & 1) == 0) {
            DAT_145ada054 |= 1;
            uint32_t crc = 0;
            BSCRC32_GenerateCRC(crc, "CombatSearchLockData", 0, 0);
            DAT_145ada050 = crc;
            key = crc;
        } else {
            key = DAT_145ada050;
        }
        registerCombatSearchLockData_f = const_cast<void*>(static_cast<const void*>(&DAT_142d75448));
        void* creator = &registerCombatSearchLockData_f;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_4();
        InsertEntry(&mgr.table, key, creator);
        registerCombatSearchLockData_f = const_cast<void*>(static_cast<const void*>(&DAT_142d75468));
    }
    return atexit(destroy_registerCombatSearchLockData);
}
}   // namespace f4m_142abf8e0

// @f4 0x142abf9e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abf9f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada034;
extern float DAT_145ada038;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada034 = fBS2HkScaleSC_f;
	DAT_145ada038 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abf9f0

// @f4 0x142abfa10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abfa20 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada024;
extern float DAT_145ada028;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada024 = fHk2BSScaleSC;
	DAT_145ada028 = fHk2BSScaleSC;
}
}   // namespace f4m_142abfa20

// @f4 0x142bed1b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bed1c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed1c0

// @f4 0x142bed1c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bed1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bed1d0

// @f4 0x142bed1d0
// `dynamic atexit destructor for 'SearchTree''
namespace f4m_142bed1e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SearchTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_SearchTree_2() { CombatBehaviorTree_dtor(&SearchTree_f); }
}   // namespace f4m_142bed1e0

// @f4 0x142bed1e0
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestInvestigateLocation''
namespace f4m_142bed1f0 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestInvestigateLocation_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestInvestigateLocation_2()
{
    autoRegisterCombatPathingRequestInvestigateLocation_f.~CreatorRegistrations();
}
}   // namespace f4m_142bed1f0

// @f4 0x142bed220
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestSearch''
namespace f4m_142bed230 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestSearch_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestSearch()
{
    autoRegisterCombatPathingRequestSearch_f.~CreatorRegistrations();
}
}   // namespace f4m_142bed230

// @f4 0x142bed260
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestSearchWander''
namespace f4m_142bed270 {
class BSPathingRequest;
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Creates the path builder of one kind of request.
class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestSearchWander_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestSearchWander()
{
    autoRegisterCombatPathingRequestSearchWander_f.~CreatorRegistrations();
}
}   // namespace f4m_142bed270

// @f4 0x142bed300
// `dynamic atexit destructor for 'registerCombatSearchLockData''
namespace f4m_142bed310 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffdc0;
extern void* registerCombatSearchLockData_f;

void destroy_registerCombatSearchLockData()
{
    registerCombatSearchLockData_f = &DAT_142cffdc0;
}
}   // namespace f4m_142bed310
