#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <cstring>
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x14116cd70
// CombatBehaviorMovementIdle::Enter   combatbehaviormisc.cpp:45
namespace f4m_14116cd80 {
// A per-thread engine block reached through the thread-local pointer at .tls + 0x8f0.
// src: reasoned name
struct ThreadBranch {
    char pad00[0x158];
    void* valueList;      // +0x158
};

// A list-like node holding the value handed to the target call.  src: reasoned name
struct ThreadLeaf {
    char pad00[0x68];
    void* value;          // +0x68
};

// The thread-local block pointer.  src: reasoned name
extern "C" __declspec(thread) ThreadBranch* CombatBehaviorController_pCurrentThread;

extern "C" void CombatController_UpdateStance(void* value);

// Forwards the value reached through the per-thread blocks.  src: reasoned name
void CombatBehaviorMovementIdle_Enter()
{
    ThreadBranch* branch = CombatBehaviorController_pCurrentThread;
    CombatController_UpdateStance(*(void**)((char*)branch->valueList + 0x68));
}
}   // namespace f4m_14116cd80

// @f4 0x14116cdb0
// CombatBehaviorTrackTarget::CombatBehaviorTrackTarget   combatbehaviormisc.cpp:60
namespace f4m_14116cdc0 {
class MemoryManager;
uint8_t * CombatBehaviorTrackTarget_ctor(uint8_t *self,float a1,bool a2);
class MemoryManager {
    friend uint8_t * CombatBehaviorTrackTarget_ctor(uint8_t *self,float a1,bool a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
uint64_t CombatTrackTargetAimController_ctor(uint8_t *, uint8_t *, uint32_t, float, bool);

inline uint32_t decref_21(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v1 + 8))(v1);
    }
    return count;
}

inline uint8_t * acc_0x68_0(uint8_t *r) { return *(uint8_t * *)(r + 0x68); }

uint8_t * CombatBehaviorTrackTarget_ctor(uint8_t *self,float a1,bool a2)
{
    int64_t *v1;
    struct { uint8_t *v; } w_this_00;
    int64_t *v2;

    v2 = (int64_t *)0x0;
    *(uint64_t *)self = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    w_this_00.v = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x48, 0, false)));
    if (w_this_00.v != (uint8_t *)0x0) {
        v2 = (int64_t *) CombatTrackTargetAimController_ctor (w_this_00.v,acc_0x68_0((uint8_t *)(*(int64_t *)(CombatBehaviorController_pCurrentThread + 0x158))),2, a1,a2);
    }
    v1 = *(int64_t **)self;
    if (v1 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)self = v2;
        if (v1 != (int64_t *)0x0) {
            v2 = v1 + 1;
            decref_21(v1, v2);
        }
    }
    return self;
}
}   // namespace f4m_14116cdc0

// @f4 0x14116ce90
// CombatBehaviorTrackTarget::~CombatBehaviorTrackTarget   combatbehaviormisc.cpp:66
namespace f4m_14116cea0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatBehaviorTrackTarget_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116cea0

// @f4 0x14116ceb0
// CombatBehaviorTrackTarget::SaveGame   combatbehaviormisc.cpp:72
namespace f4m_14116cec0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatBehaviorTrackTarget_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
}
}   // namespace f4m_14116cec0

// @f4 0x14116ced0
// CombatBehaviorTrackTarget::LoadGame   combatbehaviormisc.cpp:81
namespace f4m_14116cee0 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res14116cee0 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder14116cee0 {
    Res14116cee0* ptr;       // +0x00
};

extern "C" Res14116cee0* CombatObjectT_Load(Res14116cee0*);

void CombatBehaviorTrackTarget_LoadGame(Holder14116cee0* self, Res14116cee0* p)
{
    Res14116cee0* np = CombatObjectT_Load(p);
    Res14116cee0* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_14116cee0

// @f4 0x14116cf20
// CombatBehaviorWatchTarget::CombatBehaviorWatchTarget   combatbehaviormisc.cpp:96
namespace f4m_14116cf30 {
class MemoryManager;
uint8_t * CombatBehaviorWatchTarget_ctor(uint8_t *self,float a1,float a2,bool a3);
class MemoryManager {
    friend uint8_t * CombatBehaviorWatchTarget_ctor(uint8_t *self,float a1,float a2,bool a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;
uint64_t CombatTrackTargetAimController_ctor(uint8_t *, uint8_t *, uint32_t, float, bool);
uint8_t CombatBehaviorIdle_ctor(uint8_t *, float);

inline uint32_t decref_22(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v1 + 8))(v1);
    }
    return count;
}

inline uint8_t * acc_0x68_0(uint8_t *r) { return *(uint8_t * *)(r + 0x68); }

uint8_t * CombatBehaviorWatchTarget_ctor(uint8_t *self,float a1,float a2,bool a3)
{
    int64_t *v1;
    struct { uint8_t *v; } w_this_00;
    int64_t *v2;

    CombatBehaviorIdle_ctor((uint8_t *)self,a1);
    v2 = (int64_t *)0x0;
    *(uint64_t *)(self + 8) = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    w_this_00.v = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x48, 0, false)));
    if (w_this_00.v != (uint8_t *)0x0) {
        v2 = (int64_t *) CombatTrackTargetAimController_ctor (w_this_00.v,acc_0x68_0((uint8_t *)(*(int64_t *)(CombatBehaviorController_pCurrentThread + 0x158))),2, a2,a3);
    }
    v1 = *(int64_t **)(self + 8);
    if (v1 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(self + 8) = v2;
        if (v1 != (int64_t *)0x0) {
            v2 = v1 + 1;
            decref_22(v1, v2);
        }
    }
    return self;
}
}   // namespace f4m_14116cf30

// @f4 0x14116d010
// CombatBehaviorWatchTarget::SaveGame   combatbehaviormisc.cpp:103
namespace f4m_14116d020 {
extern "C" {
    void CombatBehaviorIdle_SaveGame(void* param);
    void CombatObjectT_Save(void* param1, void* param2);
}

struct TargetObject {
    void* vtable;
    void* unk_field_8;
};

void CombatBehaviorWatchTarget_SaveGame(TargetObject* self, void* param_rdx) {
    void* param_rdi = param_rdx;
    TargetObject* param_rbx = self;

    CombatBehaviorIdle_SaveGame(self);

    void* arg_rdx = param_rbx->unk_field_8;
    CombatObjectT_Save(param_rdi, arg_rdx);
}
}   // namespace f4m_14116d020

// @f4 0x14116d050
// CombatBehaviorWatchTarget::LoadGame   combatbehaviormisc.cpp:112
namespace f4m_14116d060 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* CombatObjectT_Load(LoadSource* a_source);

class LoadedObject_14116d060;

void CombatBehaviorIdle_LoadGame(LoadedObject_14116d060* a_object, LoadSource* a_source);

// Loads the first part through CombatBehaviorIdle_LoadGame, then the object pointer at +0x8 from the source.
class LoadedObject_14116d060
{
public:
	void CombatBehaviorWatchTarget_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_object;  // 08
};

void LoadedObject_14116d060::CombatBehaviorWatchTarget_LoadGame(LoadSource* a_source)
{
	CombatBehaviorIdle_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
}
}   // namespace f4m_14116d060

// @f4 0x14116d250
// CombatBehaviorFaceAngle::~CombatBehaviorFaceAngle   combatbehaviormisc.cpp:138
namespace f4m_14116d260 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatBehaviorFaceAngle_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116d260

// @f4 0x14116d3b0
// CombatBehaviorFaceAngle::SaveGame   combatbehaviormisc.cpp:157
namespace f4m_14116d3c0 {
// Forward declarations (not in shared headers yet, flagged Q5)
struct BGSSaveGameBuffer;
struct CombatAimController;

// Callees
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int auiNewSize); // BGSSaveGameBuffer::ExpandBuffer
extern "C" void CombatObjectT_Save(void* apSaveBuffer, unsigned __int64 aObject); // CombatObjectT<...>::Save

// BGSSaveGameBuffer layout (offsets from disassembly)
struct BGSSaveGameBuffer
{
    char pad_0[8];                 // +0x00
    void* pBuffer;                 // +0x08
    unsigned int iBufferSize;      // +0x10
    unsigned int iBufferPosition;  // +0x14
};

// CombatBehaviorFaceAngle layout (from PDB 1.10.155)
struct CombatBehaviorFaceAngle
{
    CombatAimController* spAimController; // 0x00
    float fAngle;                          // 0x08
};

// CombatBehaviorFaceAngle::SaveGame  // src: PDB 1.10.155
void CombatBehaviorFaceAngle_SaveGame(CombatBehaviorFaceAngle* aThis, BGSSaveGameBuffer* apSaveGameBuffer)
{
    float fAngle = aThis->fAngle;
    unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;

    if (newPosition > apSaveGameBuffer->iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    }

    *(float*)((char*)apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition) = fAngle;
    apSaveGameBuffer->iBufferPosition = newPosition;
    CombatObjectT_Save(apSaveGameBuffer, (unsigned __int64)aThis->spAimController);
}
}   // namespace f4m_14116d3c0

// @f4 0x14116d420
// CombatBehaviorFaceAngle::LoadGame   combatbehaviormisc.cpp:168
namespace f4m_14116d430 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
NiRefObject* CombatObjectT_Load(LoadSource* a_source);

// Loads a four-byte value at +0x8, then the object pointer at +0x0 from the source.
class LoadedObject_14116d430
{
public:
	void CombatBehaviorFaceAngle_LoadGame(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
	int                    m_value;   // 08
};

void LoadedObject_14116d430::CombatBehaviorFaceAngle_LoadGame(LoadSource* a_source)
{
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value, 4, 4);
	m_object = CombatObjectT_Load(a_source);
}
}   // namespace f4m_14116d430

// @f4 0x14116d490
// CombatBehaviorDisableAim::CombatBehaviorDisableAim   combatbehaviormisc.cpp:184
namespace f4m_14116d4a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ProcessLists
{
    uint8_t unk00[0x68];
    void* unk68;

    void* GetOwner() const { return unk68; }
};

struct ThreadData
{
    uint8_t unk000[0x158];
    ProcessLists* unk158;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct PackedArg
{
    uint16_t first;
    uint16_t second;

    PackedArg() : first(0), second(0) {}
};

class PackageObject
{
public:
    virtual ~PackageObject();
    virtual void DeleteThis();

    long refCount;

    PackageObject* CombatDisableAimController_ctor(void* owner, uint32_t value, PackedArg target);
};

template <class T>
class NiPointer
{
public:
    T* object;

    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

inline void* PoolAllocate(uint64_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct PackageHolder
{
    NiPointer<PackageObject> package;

    PackageHolder* CombatBehaviorDisableAim_ctor(uint32_t value);
};

PackageHolder* PackageHolder::CombatBehaviorDisableAim_ctor(uint32_t value)
{
    package.object = 0;
    void* memory = PoolAllocate(0x40);
    PackageObject* created = 0;
    if (memory)
        created = static_cast<PackageObject*>(memory)->CombatDisableAimController_ctor(CombatBehaviorController_pCurrentThread->unk158->GetOwner(), value, PackedArg());
    package = created;
    return this;
}
}   // namespace f4m_14116d4a0

// @f4 0x14116d5a0
// CombatBehaviorDisableAim::LoadGame   combatbehaviormisc.cpp:205
namespace f4m_14116d5b0 {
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

void CombatBehaviorDisableAim_LoadGame(ObjectHolder* holder, void* source)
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
}   // namespace f4m_14116d5b0

// @f4 0x14116d5f0
// CombatBehaviorEnableBlackboardFlag::CombatBehaviorEnableBlackboardFlag   combatbehaviormisc.cpp:219
namespace f4m_14116d600 {
unsigned __int64* CombatBehaviorEnableBlackboardFlag_ctor(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_14116d600

// @f4 0x14116d600
// CombatBehaviorEnableBlackboardFlag::Enter   combatbehaviormisc.cpp:224
namespace f4m_14116d610 {
class CombatBlackboardFlag
{
public:
    uint64_t sName;
    uint32_t uiFlag;
};

class CombatBlackboard
{
public:
    uint8_t pad00[0x48];
    uint32_t uiFlags;
};

class CombatGroup
{
public:
    uint8_t pad00[0x58];
    CombatBlackboard* pBlackboard;
};

class CombatController
{
public:
    uint8_t pad00[0x68];
    CombatGroup* pCombatGroup;
};

class CombatBehaviorThread
{
public:
    void Descend(uint32_t auiChild);

    uint8_t pad00[0x158];
    CombatController* pCombatController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorBranch
{
};

class CombatBehaviorEnableBlackboardFlag : public CombatBehaviorBranch
{
public:
    void Enter();
    const CombatBlackboardFlag* pFlag;
};

// Sets or clears a blackboard flag.
inline void SetBlackboardFlag(const CombatBlackboardFlag& kFlag, CombatBlackboard* pBlackboard, bool abValue)
{
    if (abValue)
        pBlackboard->uiFlags |= kFlag.uiFlag;
    else
        pBlackboard->uiFlags &= ~kFlag.uiFlag;
}

// src: PC_PDB_2019 0x14116d610
void CombatBehaviorEnableBlackboardFlag::Enter()
{
    SetBlackboardFlag(*pFlag, CombatBehaviorController_pCurrentThread->pCombatController->pCombatGroup->pBlackboard, true);
    CombatBehaviorController_pCurrentThread->Descend(0);
}
}   // namespace f4m_14116d610

// @f4 0x14116d650
// CombatBehaviorEnableBlackboardFlag::Exit   combatbehaviormisc.cpp:231
namespace f4m_14116d660 {
extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorEnableBlackboardFlag_Exit(uint64_t arg1)
{
    const uint64_t value251 = CombatBehaviorController_pCurrentThread;
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(value251 + 0x158);
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value291 + 0x68);
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value401 + 0x8);
    const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value361 + 0x58);
    *reinterpret_cast<uint32_t*>(value461 + 0x48) = (*reinterpret_cast<const uint32_t*>(value461 + 0x48) & (~value431));
}
}   // namespace f4m_14116d660

// @f4 0x14116d690
// CombatBehaviorEnableBlackboardFlag::SaveGame   combatbehaviormisc.cpp:239
namespace f4m_14116d6a0 {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned int* source, unsigned int size, unsigned int elementCount = 1)
    {
        if (size != sizeof(*source)) {
            SaveDataEndian(source, size, sizeof(*source), elementCount);
            return;
        }
        const unsigned int value = *source;
        const unsigned int end = position + size;
        if (end > capacity)
            ExpandBuffer(end);
        std::memcpy(buffer + position, &value, sizeof(value));
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class CombatBlackboardFlag {
public:
    unsigned int GetMask() const { return mask; }

private:
    const char* name;
    unsigned int mask;
};

class CombatBehaviorEnableBlackboardFlag {
public:
    void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    const CombatBlackboardFlag* flag;
};

// src: PC_PDB_2019 0x14116d6a0
void CombatBehaviorEnableBlackboardFlag::SaveGame(BGSSaveFormBuffer* buffer) const
{
    const unsigned int mask = flag->GetMask();
    buffer->SaveData(&mask, sizeof(mask));
}
}   // namespace f4m_14116d6a0

// @f4 0x14116d6f0
// CombatBehaviorEnableBlackboardFlag::LoadGame   combatbehaviormisc.cpp:249
namespace f4m_14116d700 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, uint32_t* out, uint32_t a, uint32_t b);
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" void* CombatBlackboardManager_GetFlag(void* self, uint32_t value);

extern "C" void CombatBehaviorEnableBlackboardFlag_LoadGame(void** out, void* self)
{
    uint32_t value = 0;
    BGSLoadGameBuffer_LoadDataEndian(self, &value, 4, 4);
    void* obj = BSTSingletonImplicit_QInstance();
    *out = CombatBlackboardManager_GetFlag(obj, value);
}
}   // namespace f4m_14116d700

// @f4 0x14116d740
// CombatBehaviorSetBlackboardFlag::CombatBehaviorSetBlackboardFlag   combatbehaviormisc.cpp:261
namespace f4m_14116d750 {
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorSetBlackboardFlag_ctor(uint64_t argument1,int64_t argument2,char argument3)

{
  uint32_t *destination1;
  int64_t value2;
  value2 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)
               (CombatBehaviorController_pCurrentThread + 0x158) + 0x68) + 0x58);
  if (argument3 != '\0') {
    destination1 = (uint32_t *)(value2 + 0x48);
    *destination1 = *destination1 | *(uint32_t *)(argument2 + 8);
    return argument1;
  }
  destination1 = (uint32_t *)(value2 + 0x48);
  *destination1 = *destination1 & ~*(uint32_t *)(argument2 + 8);
  return argument1;
}
}   // namespace f4m_14116d750

// @f4 0x14116d8e0
// CombatBehaviorCheckUnreachableTarget::Enter   combatbehaviormisc.cpp:302
namespace f4m_14116d8f0 {
class Actor;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern "C" const float AITimer_fTimer;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int GetHashValue() const { return handle; }

private:
    unsigned int handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}

private:
    float time;
};

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned char tableState[0x20];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* storage, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.GetHashValue(), 0);
        const unsigned int keyHash = hash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, keyHash, key, value, previousValue)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableEntry<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage> UnreachableTargetEntry;
typedef BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<UnreachableTargetEntry>, 8> UnreachableTargetTraits;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
    unsigned int GetSize() const { return size; }
};

class CombatUnreachableTarget {
public:
    ActorHandle GetHandle() const { return handle; }

private:
    ActorHandle handle;
    unsigned char locationAndDistance[0x24];
};

class CombatState {
public:
    BSTArray<CombatUnreachableTarget> unreachableTargets;
};

class CombatController {
public:
    unsigned char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController {
public:
    unsigned char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    unsigned char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorCheckUnreachableTarget {
public:
    void Enter();

private:
    unsigned char behaviorState[0x10];
    BSTScatterTableBase<UnreachableTargetTraits> UnreachableTargetMap;
};

// src: PC_PDB_2019 0x14116d8f0
void CombatBehaviorCheckUnreachableTarget::Enter()
{
    const CombatState* state = CombatBehaviorController_pCurrentThread->behaviorController->combatController->state;
    for (unsigned int index = 0; index < state->unreachableTargets.GetSize(); ++index) {
        const ActorHandle handle = state->unreachableTargets[index].GetHandle();
        const AITimeStamp stamp(AITimer_fTimer);
        UnreachableTargetMap.SetAt(handle, stamp);
    }
}
}   // namespace f4m_14116d8f0

// @f4 0x14116e340
// CombatBehaviorCheckUnreachableTarget::ProcessEvent   combatbehaviormisc.cpp:415
namespace f4m_14116e350 {
// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int aData, unsigned int auiSeed);
}

// The bits of a handle.  src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

// A typed handle.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// An actor.  src: PC_PDB_2019 (Actor)
class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// The current AI time (AITimer::fTimer).
extern float AITimer_fTimer;

// A point of AI time.  src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(AITimer_fTimer) {}

    float fTimeStamp;
};

struct NoOpPreviousValueFunctor {
};

struct Unknown14116e350Entry;
class Unknown14116e350Table;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash of the
// BSTHashMap<BSPointerHandle<Actor>, AITimeStamp> table.  src: f4decomp_symbols.json 0x1411725c0, 0x141181e00
bool BSTScatterTableKernel_SetAt(Unknown14116e350Table* table, Unknown14116e350Entry* apTable, unsigned int auiHashValue,
                   const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash(Unknown14116e350Table* table);

// A BSTDefaultScatterTable<BSPointerHandle<Actor>, AITimeStamp>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown14116e350Table {
public:
    void Insert(const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue, NoOpPreviousValueFunctor& handler)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey.iBits, 0);
        unsigned int hash = crc;
        while (!BSTScatterTableKernel_SetAt(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown14116e350Entry* pTable;
};

// A BSTHashMap<BSPointerHandle<Actor>, AITimeStamp>: its traits and its table.  src: PC_PDB_2019 (BSTHashMapBase layout)
struct Unknown14116e350Map {
    void SetAt(const BSPointerHandle<Actor>& aKey, const AITimeStamp& aValue)
    {
        NoOpPreviousValueFunctor handler;
        table.Insert(aKey, aValue, handler);
    }

    uint64_t traits;
    Unknown14116e350Table table;
};

class CombatPath;
class CombatAreaChangedEvent;

// Sent when a combat group finds a target it cannot reach.  src: PC_PDB_2019 (CombatUnreachableTargetAddedEvent)
class CombatUnreachableTargetAddedEvent {
public:
    Actor* pAttacker;
    Actor* pUnreachableTarget;
};

// The empty bases of a combat behavior.  src: PC_PDB_2019 (CombatBehaviorAction, CombatBehaviorEventSink)
class CombatBehaviorAction {
};

template <class T, class Event>
class CombatBehaviorEventSink {
};

// Holds a reference to a combat path.  src: PC_PDB_2019 NiPointer<CombatPath>
class Unknown14116e350PathPtr {
public:
    CombatPath* m_pObject;
};

// A timer of AI time.  src: PC_PDB_2019 (AITimer)
class AITimer {
public:
    float fStartTime;
    float fTargetTime;
};

// Waits while the combat target cannot be reached.  src: PC_PDB_2019 (CombatBehaviorCheckUnreachableTarget)
class CombatBehaviorCheckUnreachableTarget
    : public CombatBehaviorAction,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatUnreachableTargetAddedEvent>,
      public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget, const CombatAreaChangedEvent> {
public:
    void ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent);

    Unknown14116e350Map UnreachableTargetMap;
    Unknown14116e350PathPtr spPath;
    AITimer WaitTimer;
    BSPointerHandle<Actor> hCurrentTarget;
};

// Remembers when the target was found unreachable.  src: PC_PDB_2019 0x14116e350
void CombatBehaviorCheckUnreachableTarget::ProcessEvent(const CombatUnreachableTargetAddedEvent& arEvent)
{
    UnreachableTargetMap.SetAt(arEvent.pUnreachableTarget->GetActorHandle(), AITimeStamp());
}
}   // namespace f4m_14116e350

// @f4 0x14116e4d0
// CombatBehaviorCheckUnreachableTarget::LoadGame   combatbehaviormisc.cpp:448
namespace f4m_14116e4e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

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
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }

    Handle m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);

    // src: symbol map (body reconstructed from its out-of-line copy)
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle)
    {
        uint32_t uiformID = 0;
        const bool bresult = LoadFormID(uiformID);
        T* pform = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
        arHandle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(pform);
        return bresult;
    }
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;           // 00
};

// src: PC_PDB_2019
class AITimer
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (NiRefObject part of CombatObject; vtable slots from the code)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();      // slot 1

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019
class CombatPath : public CombatObject
{
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static T* Load(LoadBuffer* apLoadGameBuffer);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    T* m_pObject;
};

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* next;     // 08
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey.m_handle.m_handle, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<ActorHandle, AITimeStamp, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ActorHandle>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ActorHandle, AITimeStamp,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    UnreachableTargetTraits;

// src: PC_PDB_2019 (BSTHashMap<ActorHandle, AITimeStamp, BSTDefaultScatterTable>)
struct UnreachableTargetHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<UnreachableTargetTraits> m_table;   // 08
};

// src: PC_PDB_2019
class CombatBehaviorAction
{
public:
    void* pad00;
};

// src: PC_PDB_2019
class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    UnreachableTargetHashMap UnreachableTargetMap;  // 08
    NiPointer<CombatPath> spPath;                   // 38
    AITimer WaitTimer;                              // 40
    ActorHandle hCurrentTarget;                     // 48
};

// src: PC_PDB_2019 0x14116e4e0
void CombatBehaviorCheckUnreachableTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        AITimeStamp fupdateTimeStamp;
        ActorHandle htarget;
        apLoadGameBuffer->LoadFormID(htarget);
        fupdateTimeStamp.LoadGame(apLoadGameBuffer);
        UnreachableTargetMap.m_table.SetAt(htarget, fupdateTimeStamp);
    }
    WaitTimer.LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectSaved::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hCurrentTarget);
}
}   // namespace f4m_14116e4e0

// @f4 0x14116e690
// CombatBehaviorFollowPath::CombatBehaviorFollowPath   combatbehaviormisc.cpp:483
namespace f4m_14116e6a0 {
struct Pointer {
    void* ptr;
};

Pointer* CombatBehaviorFollowPath_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14116e6a0

// @f4 0x14116e6b0
// CombatBehaviorFollowPath::CombatBehaviorFollowPath   combatbehaviormisc.cpp:489
namespace f4m_14116e6c0 {
struct FUN_14116e6c0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: a counted pointer; the copy constructor.
struct FUN_14116e6c0_Ptr
{
    FUN_14116e6c0_Ptr* CombatBehaviorFollowPath_ctor_2(const FUN_14116e6c0_Ptr& other);
    FUN_14116e6c0_Object* object;
};

FUN_14116e6c0_Ptr* FUN_14116e6c0_Ptr::CombatBehaviorFollowPath_ctor_2(const FUN_14116e6c0_Ptr& other)
{
    object = other.object;
    FUN_14116e6c0_Object* p = other.object;
    if (p)
        _InterlockedIncrement(&p->refCount);
    object = p;
    return this;
}
}   // namespace f4m_14116e6c0

// @f4 0x14116e6d0
// CombatBehaviorFollowPath::~CombatBehaviorFollowPath   combatbehaviormisc.cpp:494
namespace f4m_14116e6e0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void CombatBehaviorFollowPath_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116e6e0

// @f4 0x14116e6f0
// CombatBehaviorFollowPath::Enter   combatbehaviormisc.cpp:499
namespace f4m_14116e700 {
struct Target_14116e700
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void Call(); // slot 7
};

struct Object_14116e700
{
    void CombatBehaviorFollowPath_Enter();

    Target_14116e700* target; // 0x00
};

// Forwards to the target.
void Object_14116e700::CombatBehaviorFollowPath_Enter()
{
    target->Call();
}
}   // namespace f4m_14116e700

// @f4 0x14116e700
// CombatBehaviorFollowPath::Update   combatbehaviormisc.cpp:506
namespace f4m_14116e710 {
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
struct CombatTaskOwner14116e710 {
    CombatTask* task;

    void CombatBehaviorFollowPath_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner14116e710::CombatBehaviorFollowPath_Update()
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
}   // namespace f4m_14116e710

// @f4 0x14116e790
// CombatBehaviorFollowPath::SaveGame   combatbehaviormisc.cpp:518
namespace f4m_14116e7a0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatBehaviorFollowPath_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
}
}   // namespace f4m_14116e7a0

// @f4 0x14116e7b0
// CombatBehaviorFollowPath::LoadGame   combatbehaviormisc.cpp:527
namespace f4m_14116e7c0 {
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

void CombatBehaviorFollowPath_LoadGame(ObjectHolder* holder, void* source)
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
}   // namespace f4m_14116e7c0

// @f4 0x14116eae0
// CombatBehaviorReturnToCombatArea::~CombatBehaviorReturnToCombatArea   combatbehaviormisc.cpp:592
namespace f4m_14116eaf0 {
// A reference-counted object: refcount at 0x08, deletion through the second
// virtual slot.  src: reasoned name
struct RefCounted
{
    virtual ~RefCounted();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;  // 0x08
};

// An owning pointer to a reference-counted object.  src: reasoned name
class RefPointer
{
public:
    ~RefPointer() throw()
    {
        RefCounted* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lRefCount = _InterlockedDecrement((long*)&pObject->m_uiRefCount);
            if (lRefCount == 0)
                pObject->DeleteThis();
        }
    }

    RefCounted* m_pObject;
};

// Two owning pointers, destroyed last-first.  src: reasoned name
struct RefPair
{
    ~RefPair() throw();

    RefPointer m_kFirst;   // 0x00
    RefPointer m_kSecond;  // 0x08
};

RefPair::~RefPair() throw()
{
}
}   // namespace f4m_14116eaf0

// @f4 0x14116ef30
// CombatBehaviorReturnToCombatArea::Update   combatbehaviormisc.cpp:682
namespace f4m_14116ef40 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14116ef40 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(uint8_t*);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

struct Vol14116ef40_14_uint32_t
{
    uint8_t pad0[0x14];
    uint32_t volatile f;
};

void CombatBehaviorReturnToCombatArea_Update(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)) + 0x28))(*(uint64_t*)(self));
    t0 = *(uint64_t*)(self);
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x14) == 6)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x28) != 5)) {
            *(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8) + 0x2c) = (uint8_t)0x0;
        }
        t1 = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed((uint8_t*)t1, true);
        CombatBehaviorThread_Ascend((uint8_t*)t1);
        return;
    } else {
        if (((((Vol14116ef40_14_uint32_t*)((uint8_t*)(uint8_t*)t0))->f - 1) > 3)) {
            CombatBehaviorThread_Ascend((uint8_t*)CombatBehaviorController_pCurrentThread);
            return;
        } else {
            return;
        }
    }
}
}   // namespace f4m_14116ef40

// @f4 0x14116efd0
// CombatBehaviorReturnToCombatArea::SaveGame   combatbehaviormisc.cpp:700
namespace f4m_14116efe0 {
extern "C" void CombatObjectT_Save(void* self, void* value);

extern "C" void CombatBehaviorReturnToCombatArea_SaveGame(void* self, void* out)
{
    void* first = *reinterpret_cast<void**>(self);
    CombatObjectT_Save(out, first);
    void* second = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    CombatObjectT_Save(out, second);
}
}   // namespace f4m_14116efe0

// @f4 0x14116f010
// CombatBehaviorReturnToCombatArea::LoadGame   combatbehaviormisc.cpp:710
namespace f4m_14116f020 {
// Points both slots of the holder at the object the callee resolves from the source, keeping each
// slot's reference count in step with the pointer it holds.

struct RefCountedObject {
    virtual void slot0();
    virtual void Destroy();
    unsigned int refCount;                 // 0x8
};

struct RefHolder {
    RefCountedObject* first;               // 0x0
    RefCountedObject* second;              // 0x8
};

RefCountedObject* CombatObjectT_Load(void* source);

void CombatBehaviorReturnToCombatArea_LoadGame(RefHolder* holder, void* source)
{
    RefCountedObject* object = CombatObjectT_Load(source);
    RefCountedObject* previous = holder->first;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        holder->first = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
            if (newRefCount == 0) {
                previous->Destroy();
            }
        }
    }
    object = CombatObjectT_Load(source);
    previous = holder->second;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
        holder->second = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount));
            if (newRefCount == 0) {
                previous->Destroy();
            }
        }
    }
}
}   // namespace f4m_14116f020

// @f4 0x14116f2a0
// CombatBehaviorFindValidLocation::Update   combatbehaviormisc.cpp:838
namespace f4m_14116f2b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
struct CombatTaskOwner {
    CombatTask* task;

    void CombatBehaviorFindValidLocation_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
// CombatBehaviorFindValidLocation::Update in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void CombatTaskOwner::CombatBehaviorFindValidLocation_Update()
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
}   // namespace f4m_14116f2b0

// @f4 0x14116f350
// CombatBehaviorFindValidLocation::LoadGame   combatbehaviormisc.cpp:859
namespace f4m_14116f360 {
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

void CombatBehaviorFindValidLocation_LoadGame(ObjectHolder* holder, void* source)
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
}   // namespace f4m_14116f360

// @f4 0x14116f980
// CombatDisableActionController::CombatDisableActionController   combatbehaviormisc.cpp:956
namespace f4m_14116f990 {
extern "C" void* DAT_142c4cc38;
extern "C" void* DAT_142d71c60;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" void Actor_GetActorHandle(void* self, void* ptr);

struct CombatDisableActionController_14116f990 {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" CombatDisableActionController_14116f990* CombatDisableActionController_ctor(CombatDisableActionController_14116f990* self, void* arg)
{
    self->vtable = &DAT_142c4cc38;
    self->refCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = &DAT_142d71c60;
    Actor_GetActorHandle(arg, &self->unk10);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x43C) |= 0x300000U;
    return self;
}
}   // namespace f4m_14116f990

// @f4 0x14116f9e0
// CombatDisableActionController::~CombatDisableActionController   combatbehaviormisc.cpp:964
namespace f4m_14116f9f0 {
struct RefCounted_14116f9f0 {
    void** vtbl;
    long refCount;
};

struct Actor_14116f9f0 {
    char pad00[0x20];
    RefCounted_14116f9f0 refObj;        // 0x20
    char pad30[0x43c - 0x30];
    uint32_t flags;                     // 0x43c
};

struct Handle_14116f9f0 {
    uint32_t handle;
};

void BSPointerHandleManagerInterface_GetSmartPointer(Handle_14116f9f0* handle, Actor_14116f9f0** out);

class CombatBase_FUN_14108a530
{
public:
    virtual ~CombatBase_FUN_14108a530() throw();
};

// src: RTTI (class name)
class CombatDisableActionController : public CombatBase_FUN_14108a530
{
public:
    virtual ~CombatDisableActionController() throw();

    char pad08[8];
    Handle_14116f9f0 handle;            // 0x10
};

struct ActorPtr_14116f9f0
{
    Actor_14116f9f0* value;
    void* extra;
    ActorPtr_14116f9f0() : value(0) {}
};

void BSPointerHandleManagerInterface_GetSmartPointer(Handle_14116f9f0* handle, ActorPtr_14116f9f0* out);

CombatDisableActionController::~CombatDisableActionController() throw()
{
    Handle_14116f9f0 h = handle;
    ActorPtr_14116f9f0 actor;
    BSPointerHandleManagerInterface_GetSmartPointer(&h, &actor);
    Actor_14116f9f0* a = actor.value;
    if (a) {
        a->flags &= 0xffcfffff;
        RefCounted_14116f9f0* obj = &a->refObj;
        if ((_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)obj)[1](obj);
        }
    }
}
}   // namespace f4m_14116f9f0

// @f4 0x14116fa60
// CombatDisableActionController::SaveGame   combatbehaviormisc.cpp:977
namespace f4m_14116fa70 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct SaveWriter;
struct CombatDisableActionController
{
    void* dispatch;
    uint64_t controllerState;
    uint32_t parentHandle;
};

void CombatObjectT_SaveGame(CombatDisableActionController* controller, SaveWriter* writer);
bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, Reference** reference);
void BGSSaveGameBuffer_SaveFormID(SaveWriter* writer, Reference* parent, bool force);

struct ParentReference
{
    Reference* pointer;
    ParentReference() : pointer(0) {}

    void Release()
    {
        if (pointer)
            pointer->count.Release();
    }
};

inline void WriteParent(SaveWriter* writer, uint32_t handle)
{
    ParentReference resolved;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &resolved.pointer);
    ParentReference parent = resolved;
    BGSSaveGameBuffer_SaveFormID(writer, parent.pointer, false);
    parent.Release();
}

void CombatDisableActionController_SaveGame(CombatDisableActionController* controller, SaveWriter* writer)
{
    CombatObjectT_SaveGame(controller, writer);
    WriteParent(writer, controller->parentHandle);
}
}   // namespace f4m_14116fa70

// @f4 0x14116fae0
// CombatDisableActionController::LoadGame   combatbehaviormisc.cpp:986
namespace f4m_14116faf0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void CombatObjectT_LoadGame();
void BGSLoadGameBuffer_LoadFormID(unsigned __int64, void*);

void CombatDisableActionController_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame();
	BGSLoadGameBuffer_LoadFormID(auiArg1, &apThis->k10);
}
}   // namespace f4m_14116faf0

// @f4 0x14116fb20
// CombatDisableActionController::GetObjectType   combatbehaviormisc.cpp:37
namespace f4m_14116fb30 {
extern uint32_t DAT_145ad9b94, DAT_145ad9b90;
extern const char DAT_142d71c88[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatDisableActionController; caches the registered type ID.
uint32_t CombatDisableActionController_GetObjectType() {
    if (!(DAT_145ad9b94 & 1)) {
        DAT_145ad9b94 |= 1;
        return DAT_145ad9b90 = CombatObjectBase_GenerateClassType(DAT_142d71c88);
    }
    return DAT_145ad9b90;
}
}   // namespace f4m_14116fb30

// @f4 0x14116fcf0
// <lambda_22b4460330db9b0fa76196f0e02b73c8>::operator()   combatbehaviormisc.cpp:438
namespace f4m_14116fd00 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct SaveWriter;
struct SavedTransform;

struct SaveContext
{
    SaveWriter* writer;
};

struct ParentWriter
{
    SaveContext* context;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, Reference** reference);
void BGSSaveGameBuffer_SaveFormID(SaveWriter* writer, Reference* parent, bool force);
void AITimeStamp_SaveGame(SavedTransform* transform, SaveWriter* writer);

struct ParentReference
{
    Reference* pointer;
    ParentReference() : pointer(0) {}

    void Release()
    {
        if (pointer)
            pointer->count.Release();
    }
};

inline void WriteParent(SaveWriter* writer, uint32_t handle)
{
    ParentReference resolved;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, &resolved.pointer);
    ParentReference parent = resolved;
    BGSSaveGameBuffer_SaveFormID(writer, parent.pointer, false);
    parent.Release();
}

uint32_t lambda_22b44603_op_call(ParentWriter* visitor, const uint32_t& parentHandle, SavedTransform* transform)
{
    WriteParent(visitor->context->writer, parentHandle);
    AITimeStamp_SaveGame(transform, visitor->context->writer);
    return 1;
}
}   // namespace f4m_14116fd00

// @f4 0x14116fd80
// CombatPathingGoalPolicyReturnToCombatArea::IsGoal   combatbehaviormisc.cpp:622
namespace f4m_14116fd90 {
// src: PC_PDB_2019 0x14116fd90 (declaration types; members are read and written at byte offsets)

bool CombatUtilities_FindValidNavmeshLocation(uint8_t*, float, uint8_t, uint8_t*);
void BSPathingLocation_ctor(uint8_t*, uint8_t*);
void BSPathingLocation_dtor(uint8_t*);

bool CombatPathingGoalPolicyReturnToCombatArea_IsGoal(uint8_t* self, uint8_t* a1)
{
    uint64_t l38[6];
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t t5;
    float t6;
    bool r7;
    uint64_t t8;
    uint64_t t9;
    uint64_t r10;
    uint8_t* t11;
    float t12;
    float t13;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint64_t, float))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x38))(t0, ((uint64_t)a1 + (uint64_t)0x10), 0.0f);
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        *(uint32_t*)(self + 0x30) = *(uint32_t*)(a1 + 0x10);
        *(uint32_t*)(self + 0x34) = *(uint32_t*)(a1 + 0x14);
        *(uint32_t*)(self + 0x38) = *(uint32_t*)(a1 + 0x18);
        BSPathingLocation_ctor(((uint8_t*)l38), a1);
        t3 = *(uint64_t*)(self);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x170);
        t5 = *(uint8_t*)((uint8_t*)(uint8_t*)t4 + 0xdc);
        t6 = *(float*)((uint8_t*)(uint8_t*)t4 + 0xc0);
        r7 = CombatUtilities_FindValidNavmeshLocation(((uint8_t*)l38), t6, (uint8_t)t5, ((uint8_t*)l38));
        if (((uint8_t)r7 != (uint8_t)0x0)) {
            t8 = *(uint64_t*)(self + 0x28);
            t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
            r10 = ((uint64_t (*)(uint64_t, uint8_t*, float))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x38))(t8, ((uint8_t*)l38), 0.0f);
            t11 = *(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x38);
            if (((uint8_t)r10 != (uint8_t)0x0)) {
                t12 = *(float*)((uint8_t*)l38 + 0x4);
                *(float*)(self + 0x30) = *(float*)((uint8_t*)l38);
                t13 = *(float*)((uint8_t*)l38 + 0x8);
                *(float*)(self + 0x34) = t12;
                *(float*)(self + 0x38) = t13;
                v0 = r10;
            } else {
                v0 = (uint64_t)0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        BSPathingLocation_dtor(((uint8_t*)l38));
        return true;
    } else {
        if ((*(uint64_t*)(a1) == *(uint64_t*)(self + 0x8))) {
            if ((*(uint16_t*)(a1 + 0x8) == (uint16_t)*(uint16_t*)(self + 0x10))) {
                *(uint32_t*)(self + 0x30) = *(uint32_t*)(self + 0x18);
                *(uint32_t*)(self + 0x34) = *(uint32_t*)(self + 0x1c);
                *(uint32_t*)(self + 0x38) = *(uint32_t*)(self + 0x20);
                return true;
            } else {
                return false;
            }
        } else {
            return false;
        }
    }
}
}   // namespace f4m_14116fd90

// @f4 0x14116fea0
// CombatPathingGoalPolicyReturnToCombatArea::SaveGame   combatbehaviormisc.cpp:644
namespace f4m_14116feb0 {
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatPathingGoalPolicyReturnToCombatArea_SaveGame(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    CombatObjectT_Save(arg2, value131);
    const float value441 = *reinterpret_cast<const float*>(arg1 + 0x30);
    const float value491 = *reinterpret_cast<const float*>(arg1 + 0x34);
    const float value541 = *reinterpret_cast<const float*>(arg1 + 0x38);
    const uint32_t value601 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value661 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value601 + 12) <= value661)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value601 + 12));
    }
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<float*>((static_cast<uint64_t>(value811) + value841)) = value441;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value811) + value841) + 0x4) = value491;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value811) + value841) + 0x8) = value541;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value601 + 12);
    return (static_cast<uint64_t>(value811) + value841);
}
}   // namespace f4m_14116feb0

// @f4 0x14116ff30
// CombatPathingGoalPolicyReturnToCombatArea::LoadGame   combatbehaviormisc.cpp:654
namespace f4m_14116ff40 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;


NiRefObject* CombatObjectT_Load(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// Assigns the object pointer at +0x28 from the source, then reads the point at +0x30.
class LoadedObject_14116ff40
{
public:
	void CombatPathingGoalPolicyReturnToCombatArea_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_object;  // 28
	NiPoint3               m_point;   // 30
};

void LoadedObject_14116ff40::CombatPathingGoalPolicyReturnToCombatArea_LoadGame(LoadSource* a_source)
{
	m_object = CombatObjectT_Load(a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point, 12, 4);
}
}   // namespace f4m_14116ff40

// @f4 0x1411700e0
// CombatPathingGoalPolicyFindValidLocation::SaveGame   combatbehaviormisc.cpp:809
namespace f4m_1411700f0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls_1411700f0_src {
    uint8_t unk00[8];
    float x;
    float y;
    float z;
    uint8_t unk14;
};

struct Cls_1411700f0_dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void CombatPathingGoalPolicyFindValidLocation_SaveGame(Cls_1411700f0_src* src, Cls_1411700f0_dst* dst)
{
    uint32_t edi = dst->size + 0xc;
    float x = src->x;
    float y = src->y;
    float z = src->z;
    if (edi > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, edi);
    }
    uint8_t* p = dst->data + dst->size;
    *reinterpret_cast<float*>(p) = x;
    *reinterpret_cast<float*>(p + 4) = y;
    *reinterpret_cast<float*>(p + 8) = z;
    dst->size = edi;
    uint8_t b = src->unk14;
    ++edi;
    if (edi > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, edi);
    }
    dst->data[dst->size] = b;
    dst->size = edi;
}
}   // namespace f4m_1411700f0

// @f4 0x141170190
// CombatPathingGoalPolicyFindValidLocation::LoadGame   combatbehaviormisc.cpp:819
namespace f4m_1411701a0 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t CombatPathingGoalPolicyFindValidLocation_LoadGame(uint64_t arg1, uint64_t arg2)
{
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x8, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x14, 1, 1);
}
}   // namespace f4m_1411701a0

// @f4 0x1411701f0
// <lambda_784802ba15f533461e2aafa91c60624b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141170200 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_784802ba_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141170200

// @f4 0x141170300
// <lambda_0bf6f1acb4272325672a14157f76dba8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141170310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0bf6f1ac_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141170310

// @f4 0x141170320
// <lambda_0bf6f1acb4272325672a14157f76dba8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141170330 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_0bf6f1ac(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141170330

// @f4 0x141170430
// <lambda_a855c8554bf3c85c5d4297fcf252f89d>::operator()   combatsharedpath.inl:260
namespace f4m_141170440 {
struct Object_141170440 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141170440 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141170440 handleRef;
};

struct PathSource_141170440 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141170440 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_141170440* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_141170440 {
    Params_141170440* params;
};

struct __declspec(align(16)) ReferenceHolder_141170440 {
    Reference_141170440* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_141170440** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_141170440* reference, const void* points);

static inline const void* PointsOrNull_141170440(const PathSource_141170440* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141170440(const Filter_141170440* self, Reference_141170440* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_141170440(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141170440
int lambda_a855c855_op_call(Filter_141170440* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141170440 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_141170440* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141170440(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141170440

// @f4 0x141170500
// <lambda_4252cc05c0d3d76b3fb3dce00e1d2104>::operator()   combatsharedpath.inl:260
namespace f4m_141170510 {
struct Reference_141170440;
struct Reference_140853bf0;

struct Object_141170510 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_141170510 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_141170510 handleRef;
};

struct PathSource_141170510 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_141170510 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_141170510* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_141170510 {
    Params_141170510* params;
};

struct __declspec(align(16)) ReferenceHolder_141170510 {
    Reference_141170510* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_141170440**);
float CombatUtilities_CalculateDistanceSquared(Reference_141170440*,const void*);

static inline const void* PointsOrNull_141170510(const PathSource_141170510* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_141170510(const Filter_141170510* self, Reference_141170510* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_141170440*)((Reference_140853bf0*)reference), PointsOrNull_141170510(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141170510
int lambda_4252cc05_op_call(Filter_141170510* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_141170510 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_141170440**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_141170510* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_141170510(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_141170510

// @f4 0x141170aa0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_4252cc05c0d3d76b3fb3dce00e1d2104> >   bstarray.h:614
namespace f4m_141170ab0 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &handle, Actor *&reference);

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
  char request[0x78];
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
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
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
}   // namespace f4m_141170ab0

// @f4 0x141170cb0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_a855c8554bf3c85c5d4297fcf252f89d> >   bstarray.h:614
namespace f4m_141170cc0 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned &handle, Actor *&reference);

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
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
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
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor &visit,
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
}   // namespace f4m_141170cc0

// @f4 0x141171c10
// CombatBehaviorStack::Deallocate<CombatBehaviorFindValidLocation>   combatbehaviorstack.inl:138
namespace f4m_141171c20 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_3(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141171c20

// @f4 0x141171c40
// CombatBehaviorStack::Deallocate<CombatBehaviorFindValidLocationLargeActor>   combatbehaviorstack.inl:138
namespace f4m_141171c50 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_4(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141171c50

// @f4 0x141171c70
// CombatBehaviorStack::Deallocate<CombatBehaviorFindValidLocationOnNavmesh>   combatbehaviorstack.inl:138
namespace f4m_141171c80 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_5(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_141171c80

// @f4 0x141171ca0
// CombatBehaviorStack::Deallocate<CombatBehaviorReturnToCombatArea>   combatbehaviorstack.inl:138
namespace f4m_141171cb0 {
// A reference-counted object that removes itself when its last reference goes.
struct RefObject {
    long refCount;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // Drops one reference; returns the decremented count.
    long DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count;
    }
};

// Releases one reference; the object deletes itself when the count reaches zero.
static void ReleaseObject(RefObject* object) {
    if (object) {
        long count = object->DecRefCount();
        if (count == 0)
            object->DeleteThis();
    }
}

struct StackRecord {
    RefObject* first;
    RefObject* second;
};

// Byte-addressed stack of 16-byte records.
struct ByteStack {
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Pops the last record from a byte-counted stack, releasing the two objects it
// holds, then drops the stack's used byte count.
void CombatBehaviorStack_Deallocate_6(ByteStack* self) {
    StackRecord* record = (StackRecord*)(self->data + (self->size - 16));
    ReleaseObject(record->second);
    ReleaseObject(record->first);
    self->size -= 16;
}
}   // namespace f4m_141171cb0

// @f4 0x1411741d0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,Combat   combatpathbuilder.inl:203
namespace f4m_1411741e0 {
struct Search;

// The helper subobject that stores the owner and its world.
struct Sub
{
    Search* owner;         // 0x00
    void* world;           // 0x08
    uint32_t field10;      // 0x10
    uint8_t flag14;        // 0x14
    float value18;         // 0x18
    uint8_t flag1c;        // 0x1c
};

// The pathing search object.
struct Search
{
    void* vtable;          // 0x000
    unsigned char pad008[0x168];
    void* world;           // 0x170
    unsigned char pad178[0x50];
    int32_t state;         // 0x1c8
    void* owner;           // 0x1d0
    float first;           // 0x1d8
    float second;          // 0x1dc
    float third;           // 0x1e0
    volatile uint8_t flag1e4;  // 0x1e4
    unsigned char pad1e5[3];
    Sub sub;               // 0x1e8
};

extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" void* DAT_142d736d8[];
extern "C" void CombatNavmeshSearch_ctor(void* self, void* first, void* second);
extern "C" void CombatPathingSearchPolicyStandard_Setup(Sub* sub, Search* owner);
extern "C" float CombatTunnelPathController_CalculateTunnelCost(void* world);

// Initialises the search object.
extern "C" Search* CombatNavmeshSearchT_ctor(Search* self, void* first, void* second)
{
    CombatNavmeshSearch_ctor(self, first, second);

    self->owner = 0;
    self->first = NiPoint3_ZERO;
    self->second = DAT_145c08da4;
    self->third = DAT_145c08da8;
    self->flag1e4 = 0;

    Sub* sub = &self->sub;
    sub->owner = 0;
    sub->world = 0;
    sub->flag14 = 0;
    sub->value18 = 0.0f;
    sub->flag1c = 0;
    sub->field10 = 0x10000;

    self->vtable = DAT_142d736d8;
    void** worldVtable = *(void***)self->world;
    typedef bool (*Check)(void* world, void* owner);
    if (!reinterpret_cast<Check>(worldVtable[0x40 / 8])(self->world, self))
        self->state = 2;

    self->owner = self;
    CombatPathingSearchPolicyStandard_Setup(sub, self);

    void* world = sub->owner->world;
    sub->value18 = CombatTunnelPathController_CalculateTunnelCost(world);
    sub->flag1c = 0;
    return self;
}
}   // namespace f4m_1411741e0

// @f4 0x1411742a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_1411742b0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
        : x(other.x)
        , y(other.y)
        , z(other.z)
    {
    }
};

extern "C" char DAT_142d73678[];
extern "C" NiPoint3 NiPoint3_ZERO;

extern "C" void* CombatNavmeshSearch_ctor(void* self, void* apBuilder, const void* arspRequest);
extern "C" void CombatPathingSearchPolicyStandard_Setup(void* self, void* search);

struct CombatNavmeshSearch;

struct VirtualObj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual bool f8(CombatNavmeshSearch*);
};

struct CombatNavmeshSearch {
    void* vtable;
    uint8_t pad8[0x168];
    VirtualObj* goal;
    uint8_t pad178[0x50];
    uint32_t status;
    uint32_t pad1cc;

    CombatNavmeshSearch(void* apBuilder, const void* arspRequest)
    {
        CombatNavmeshSearch_ctor(this, apBuilder, arspRequest);
    }
};

struct GoalPolicy {
    void* search;
    NiPoint3 pos;
    uint8_t flag;
    uint8_t pad15[3];

    GoalPolicy()
        : search(0)
        , pos(NiPoint3_ZERO)
        , flag(0)
    {
    }
};

struct SearchPolicy {
    uint64_t a;
    uint64_t b;
    uint16_t c;
    uint8_t d;
    uint8_t e;
    uint8_t f;

    SearchPolicy()
        : a(0)
        , b(0)
        , c(0)
        , d(1)
        , e(0)
        , f(0)
    {
    }
};

struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {
    CombatNavmeshSearchT(void* apBuilder, const void* arspRequest);
};

CombatNavmeshSearchT::CombatNavmeshSearchT(void* apBuilder, const void* arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
    , GoalPolicy()
    , SearchPolicy()
{
    ((void**)this)[0] = DAT_142d73678;
    if (!goal->f8(this))
    {
        status = 2;
    }
    search = this;
    CombatPathingSearchPolicyStandard_Setup(static_cast<SearchPolicy*>(this), this);
}
}   // namespace f4m_1411742b0

// @f4 0x141174360
// CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,Comb   combatpathbuilder.inl:203
namespace f4m_141174370 {
extern "C" void CombatNavmeshSearch_ctor(void* self);
extern "C" void CombatPathingGoalPolicyLocation_SetupGoal(void* self, void* arg);
extern "C" void CombatPathingSearchPolicyStandard_Setup(void* self, void* arg);
extern "C" float CombatTunnelPathController_CalculateTunnelCost(void* self);
extern "C" void* DAT_142d735b8;

struct Cls_141174370 {
    void* vtable;
    uint8_t unk08[0x168];
    void* unk170;
    uint8_t unk178[0x50];
    uint32_t unk1c8;
    void* unk1d0;
    uint8_t unk1d8[0x20];
    void* unk1f8;
    uint8_t unk200[0x10];
    void* unk210;
    void* unk218;
    uint32_t unk220;
    uint8_t unk224;
    uint8_t unk225[3];
    uint32_t unk228;
    uint8_t unk22c;
    uint8_t unk22d[3];
};

struct Sub_141174370 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[3];
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" Cls_141174370* CombatNavmeshSearchT_ctor_2(Cls_141174370* self)
{
    CombatNavmeshSearch_ctor(self);
    self->unk1d0 = nullptr;
    self->unk1f8 = nullptr;
    Sub_141174370* rdi = reinterpret_cast<Sub_141174370*>(reinterpret_cast<uint8_t*>(self) + 0x210);
    rdi->unk00 = nullptr;
    rdi->unk08 = nullptr;
    rdi->unk14 = 0;
    rdi->unk18 = 0;
    rdi->unk1c = 0;
    rdi->unk10 = 0x10000;
    void* p170 = self->unk170;
    self->vtable = &DAT_142d735b8;
    void** vtbl = *reinterpret_cast<void***>(p170);
    bool ok = reinterpret_cast<bool(*)(void*, void*)>(vtbl[8])(p170, self);
    if (!ok) {
        self->unk1c8 = 2;
    }
    self->unk1d0 = self;
    void* p170b = self->unk170;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    CombatPathingGoalPolicyLocation_SetupGoal(&self->unk1d0, p170b);
    void* p = self->unk1d0;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x168);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0xad) = 1;
    CombatPathingSearchPolicyStandard_Setup(rdi, self);
    void* s = rdi->unk00;
    void* t = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(s) + 0x170);
    float f = CombatTunnelPathController_CalculateTunnelCost(t);
    rdi->unk1c = 0;
    *reinterpret_cast<float*>(&rdi->unk18) = f;
    return self;
}
}   // namespace f4m_141174370

// @f4 0x1411748f0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatShar   combatpath.h:252
namespace f4m_141174900 {
// src: modding community (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;
extern const void* DAT_142d72ef8[];

void CombatSharedPathT_ctor_2(void* path);

struct PathRequestState
{
    void* unk00;
    void* unk08;
    NiPoint3 location;
    bool unk1C;
    void* unk20;
    void* unk28;
    uint32_t unk30;
    bool unk34;

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        location = NiPoint3_ZERO;
        unk1C = false;
        unk20 = 0;
        unk28 = 0;
        unk34 = false;
        uint32_t* slot = &unk30;
        *slot = 0x10000;
    }
};

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> (src: RTTI vtable)
struct CoveredPathFindValidLocation
{
    const void* const* vtable;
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    PathRequestState request;

    CoveredPathFindValidLocation* CombatPathT_ctor_9();
};

CoveredPathFindValidLocation* CoveredPathFindValidLocation::CombatPathT_ctor_9()
{
    CombatSharedPathT_ctor_2(this);
    request.Init();
    vtable = DAT_142d72ef8;
    return this;
}
}   // namespace f4m_141174900

// @f4 0x141174b40
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatSharedPathT   combatpath.h:252
namespace f4m_141174b50 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the path base, then the request
// part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // default point

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_ctor_4(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_ctor_4(this); }
    virtual ~CombatSharedPathT();

    char unk08[0x98 - 0x08];
};

class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingSearchPolicyStandard;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(NiPoint3_ZERO), unk1c(0), unk20(0), unk28(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    NiPoint3 position;     // +10
    bool unk1c;            // +1c
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace f4m_141174b50

// @f4 0x141174d90
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::CombatPathT<CombatCoveredPath,CombatPathR   combatpath.h:252
namespace f4m_141174da0 {
struct PathVtable;
extern const PathVtable DAT_142d72cf8;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Point3
{
    float x;
    float y;
    float z;

    void Set(const float& newX, const float& newY, const float& newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct CombatCoveredPath
{
    const PathVtable* dispatch;
    uint32_t referenceCount;
    uint8_t coveredPathState[0x6c];
};

void CombatCoveredPath_ctor_2(CombatCoveredPath* path);

struct CombatPath : CombatCoveredPath
{
    void* request;
    void* goal;
    Point3 destination;
    bool hasDestination;
    void* searchContext;
    void* goalContext;
    uint32_t searchFlags;
    bool complete;

    CombatPath* CombatPathT_ctor_12();
};

CombatPath* CombatPath::CombatPathT_ctor_12()
{
    CombatCoveredPath_ctor_2(this);
    request = 0;
    goal = 0;
    destination.Set(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    hasDestination = false;
    searchContext = 0;
    goalContext = 0;
    complete = false;
    searchFlags = 0x10000;
    dispatch = &DAT_142d72cf8;
    return this;
}
}   // namespace f4m_141174da0

// @f4 0x141175240
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyS   combatpathingrequestgeneric.h:58
namespace f4m_141175250 {
// CombatPathingRequestGeneric_ctor_2: CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric  // src: PDB 1.10.155

extern const unsigned char DAT_142d72b58[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// CombatPathingRequest::CombatPathingRequest  // src: PDB 1.10.155
extern "C" void CombatPathingRequest_ctor(void* apThis);

struct NiPoint3Fields
{
    float x;
    float y;
    float z;
};

// CombatPathingGoalPolicyFindValidLocation  // src: PDB 1.10.155
struct GoalPolicyData
{
    void* pSearch;                      // +0x00
    NiPoint3Fields GoalLocation;        // +0x08
    unsigned char ucTraversalFlags;     // +0x14
};

// CombatPathingSearchPolicyStandard  // src: PDB 1.10.155
struct SearchPolicyData
{
    void* pSearch;                      // +0x00
    void* pRequest;                     // +0x08
    bool bBackwardSearch;               // +0x10
    bool bLargeActor;                   // +0x11
    bool bCanWalk;                      // +0x12
    bool bCanSwim;                      // +0x13
    bool bCanFloat;                     // +0x14
};

// CombatPathingRequestGeneric<...>  // src: PDB 1.10.155
struct CombatPathingRequestGenericData
{
    const void* vftable;                // +0x000
    char base[0x168 - 0x08];
    GoalPolicyData GoalData;            // +0x168
    SearchPolicyData SearchData;        // +0x180
};

CombatPathingRequestGenericData* CombatPathingRequestGeneric_ctor_2(CombatPathingRequestGenericData* this_)
{
    CombatPathingRequest_ctor(this_);
    this_->vftable = (const void*)DAT_142d72b58;
    this_->GoalData.pSearch = nullptr;
    NiPoint3Fields* goal = &this_->GoalData.GoalLocation;
    goal->x = NiPoint3_ZERO;
    goal->y = DAT_145c08da4;
    goal->z = DAT_145c08da8;
    this_->GoalData.ucTraversalFlags = 0;
    this_->SearchData.pSearch = nullptr;
    this_->SearchData.pRequest = nullptr;
    this_->SearchData.bBackwardSearch = false;
    this_->SearchData.bLargeActor = false;
    this_->SearchData.bCanWalk = true;
    this_->SearchData.bCanSwim = false;
    this_->SearchData.bCanFloat = false;
    return this_;
}
}   // namespace f4m_141175250

// @f4 0x141175400
// CombatBehaviorTreeCheckUnreachableTarget::CombatBehaviorTreeCheckUnreachableTarget   combatbehaviormisc.cpp:274
namespace f4m_141175410 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const DAT_142d71cb0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "CheckUnreachableTarget": constructor of CombatBehaviorTreeCheckUnreachableTarget
CombatBehaviorTreeCheckUnreachableTarget* ConstructCombatBehaviorTreeCheckUnreachableTarget(CombatBehaviorTreeCheckUnreachableTarget* tree)
{
    CombatBehaviorTree_ctor(tree, "CheckUnreachableTarget");
    tree->vtable = DAT_142d71cb0;
    return tree;
}
}   // namespace f4m_141175410

// @f4 0x141175430
// CombatBehaviorTreeFindValidLocation::CombatBehaviorTreeFindValidLocation   combatbehaviormisc.cpp:736
namespace f4m_141175440 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const DAT_142d72198[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "FindValidLocation": constructor of CombatBehaviorTreeFindValidLocation
CombatBehaviorTreeFindValidLocation* ConstructCombatBehaviorTreeFindValidLocation(CombatBehaviorTreeFindValidLocation* tree)
{
    CombatBehaviorTree_ctor(tree, "FindValidLocation");
    tree->vtable = DAT_142d72198;
    return tree;
}
}   // namespace f4m_141175440

// @f4 0x141175460
// CombatBehaviorTreeReturnToCombatArea::CombatBehaviorTreeReturnToCombatArea   combatbehaviormisc.cpp:578
namespace f4m_141175470 {
struct CombatBehaviorTree
{
    const void* dispatch;
};

extern const void* DAT_142d71d70[];
CombatBehaviorTree* CombatBehaviorTree_ctor(CombatBehaviorTree* tree, const char* name);

CombatBehaviorTree* CombatBehaviorTreeReturnToCombatArea_ctor(CombatBehaviorTree* tree)
{
    CombatBehaviorTree_ctor(tree, "ReturnToCombatArea");
    tree->dispatch = DAT_142d71d70;
    return tree;
}
}   // namespace f4m_141175470

// @f4 0x1411783a0
// CombatBehaviorFindValidLocation::`scalar deleting destructor'
namespace f4m_1411783b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* CombatBehaviorFindValidLocation_scalar_deleting_destructor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_1411783b0

// @f4 0x141178410
// CombatBehaviorFindValidLocationLargeActor::`scalar deleting destructor'
namespace f4m_141178420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct RefCounted {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Holder {
    RefCounted* object;
};

// Releases the held object, then frees the holder when the low flag bit is set.
Holder* CombatBehaviorFindValidLocationLargeActor_scalar_deleting_destructor(Holder* holder, uint32_t flags)
{
    RefCounted* object = holder->object;
    if (object) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, holder, 0);
    }

    return holder;
}
}   // namespace f4m_141178420

// @f4 0x141178480
// CombatBehaviorFindValidLocationOnNavmesh::`scalar deleting destructor'
namespace f4m_141178490 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ReferenceCounted
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long references;
};

struct ReferenceHolder
{
    ReferenceCounted* pointer;
    ReferenceHolder* CombatBehaviorFindValidLocationOnNavmesh_scalar_deleting_destructor(unsigned flags);
};

ReferenceHolder* ReferenceHolder::CombatBehaviorFindValidLocationOnNavmesh_scalar_deleting_destructor(unsigned flags)
{
    ReferenceCounted* object = pointer;
    if (object && _InterlockedDecrement(&object->references) == 0)
        object->DeleteThis();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_141178490

// @f4 0x1411784f0
// CombatBehaviorReturnToCombatArea::`scalar deleting destructor'
namespace f4m_141178500 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorReturnToCombatArea_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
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
}   // namespace f4m_141178500

// @f4 0x141178580
// CombatDisableActionController::`scalar deleting destructor'
namespace f4m_141178590 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableActionController;

void CombatDisableActionController_dtor(CombatDisableActionController* object);  // CombatDisableActionController's destructor

// src: RTTI (slot 0 of CombatDisableActionController's vtable, .?AVCombatDisableActionController@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatDisableActionController* object, unsigned int flags)
{
    CombatDisableActionController_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141178590

// @f4 0x14117a290
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard> >::CloneRequest   combatpath.h:295
namespace f4m_14117a2a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_2(void* mem);
}

struct _14117a2a0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14117a2a0_Ref* other);
    long refCount;
};

struct _14117a2a0_Ptr {
    _14117a2a0_Ref* ptr;
    _14117a2a0_Ref* Assign(_14117a2a0_Ref* rhs) {
        _14117a2a0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x198, attaches it, and updates the pointer.
// src: reasoned name
_14117a2a0_Ref* AttachNewChild_14117a2a0(_14117a2a0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0x198, 0, false);
    _14117a2a0_Ref* obj = mem ? (_14117a2a0_Ref*)CombatPathingRequestGeneric_ctor_2(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_14117a2a0

// @f4 0x14117a5f0
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,Comba   bstcreatefactory.h:110
namespace f4m_14117a600 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_9(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_9(memory);
    }
    return 0;
}
}   // namespace f4m_14117a600

// @f4 0x14117a690
// BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObject   bstcreatefactory.h:110
namespace f4m_14117a6a0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_14(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_14(memory);
    }
    return 0;
}
}   // namespace f4m_14117a6a0

// @f4 0x14117a730
// BSTDerivedCreator<CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Creat   bstcreatefactory.h:110
namespace f4m_14117a740 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_12(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_12(memory);
    }
    return 0;
}
}   // namespace f4m_14117a740

// @f4 0x14117a7d0
// BSTDerivedCreator<CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14117a7e0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};


extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

extern NiPoint3 NiPoint3_ZERO;

class CombatObjectBase
{
};

class CombatPathingGoalPolicyFindValidLocation
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
};

class CombatPathDestinationNone
{
};

class CombatPath : public NiRefObject
{
public:
    virtual void DummyPath();
    CombatPath() throw()
    {
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        field30 = 0;
        field38 = 0;
        field40 = 0;
        field48 = 0;
        field50 = NiPoint3_ZERO;
        field5c = 0;
        field60 = 0;
        field68 = 0;
        field74 = 0;
    }

    struct Field10 { uint32_t value; Field10() : value(0) {} } field10;
    uint32_t pad14[3];
    float bounds[4];
    void* field30;
    uint32_t field38;
    uint32_t pad3c;
    void* field40;
    void* field48;
    NiPoint3 field50;
    uint8_t field5c;
    void* field60;
    void* field68;
    uint32_t flags;
    uint8_t field74;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPath
{
public:
    CombatPathT() throw() { flags = 0x10000; }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> Path_14117a7e0;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* BSTDerivedCreator_Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<Path_14117a7e0, CombatObjectBase>::BSTDerivedCreator_Create()
{
    return (CombatObjectBase*)new Path_14117a7e0();
}
}   // namespace f4m_14117a7e0

// @f4 0x14117a910
// BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_14117a920 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x198, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_2(memory);
    }
    return 0;
}
}   // namespace f4m_14117a920

// @f4 0x14117a9f0
// BSTDerivedCreator<CombatDisableActionController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14117aa00 {
// src: RTTI. BSTDerivedCreator<CombatDisableActionController, CombatObjectBase>, virtual slot 1: creates a new
// disable-action controller (MemoryManager-allocated NiRefObject, counted in the live-object total, fields cleared).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
extern volatile long NiRefObject_ms_uiObjects;     // NiRefObject live object count
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatObjectBase)
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:
};

// src: RTTI (CombatDisableActionController)
class CombatDisableActionController : public CombatObjectBase
{
public:
    CombatDisableActionController() {}
    virtual ~CombatDisableActionController();

    struct State { State() : value(0) {} uint32_t value; } unk10;   // 10
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return new Derived;
}

template class BSTDerivedCreator<CombatDisableActionController, CombatObjectBase>;
}   // namespace f4m_14117aa00

// @f4 0x14117c2c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14117c2d0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_Exit_2(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14117c2d0

// @f4 0x14117c300
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14117c310 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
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
class CombatBehaviorFindValidLocationLargeActor {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorFindValidLocationLargeActor::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFindValidLocationLargeActor_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorFindValidLocationLargeActor>()->CombatBehaviorFindValidLocationLargeActor_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFindValidLocationLargeActor::Context) + 3) & ~3u;
    CombatBehaviorFindValidLocationLargeActor::Context* context = reinterpret_cast<CombatBehaviorFindValidLocationLargeActor::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_14117c310

// @f4 0x14117c340
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14117c350 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long refCount;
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
class CombatBehaviorFindValidLocationOnNavmesh {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
    };

    // CombatBehaviorFindValidLocationOnNavmesh::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFindValidLocationOnNavmesh_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::Exit(CombatBehaviorThread* thread)
{
    thread->GetObject<CombatBehaviorFindValidLocationOnNavmesh>()->CombatBehaviorFindValidLocationOnNavmesh_Exit();
    CombatBehaviorStack& stack = thread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorFindValidLocationOnNavmesh::Context) + 3) & ~3u;
    CombatBehaviorFindValidLocationOnNavmesh::Context* context = reinterpret_cast<CombatBehaviorFindValidLocationOnNavmesh::Context*>(stack.buffer + (stack.size - popped));
    context->~Context();
    stack.size -= popped;
}
}   // namespace f4m_14117c350

// @f4 0x14117c380
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>::Exit   combatbehaviortreenode.inl:25
namespace f4m_14117c390 {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* data;      // +0x0
    uint32_t capacity;  // +0x8
    uint32_t byteSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_Exit_3(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->data + (list->byteSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->byteSize -= 16;
}
}   // namespace f4m_14117c390

// @f4 0x14117fef0
// CombatBehaviorTreeFindValidLocation::Initialize   combatbehaviormisc.cpp:738
namespace f4m_14117ff00 {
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


struct ActorReference { virtual ~ActorReference(); };
struct ActorState { virtual ~ActorState(); };
struct Actor : ActorReference, ActorState {
    bool Actor_IsOnInvalidTriangle() const;
    bool Actor_IsOnWaterTriangle() const;
};
typedef bool (Actor::*ActorTest)() const;
struct ActorExpression { ActorTest test; };
struct ConstantNode : TreeNode { TreeNode* child; int value; };
struct ActorNode : TreeNode { TreeNode* child; ActorExpression expression; };
extern const char DAT_142d73418;
extern const char DAT_142d0bf28;
extern const char DAT_142d73358;
extern const char DAT_142d70568;
extern const char DAT_142d73298;
extern const char DAT_142d69c78;

void CombatBehaviorTreeFindValidLocation_Initialize(BehaviorTree* tree)
{
    ActorExpression largeActor = { &Actor::Actor_IsOnInvalidTriangle };
    ActorExpression generalActor = { &Actor::Actor_IsOnWaterTriangle };
    TreeNode* navmesh;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d73418;
        navmesh = storage;
    } else {
        navmesh = 0;
    }
    ConstantNode* navmeshValue;
    if (ConstantNode* storage = AllocateNode<ConstantNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0bf28;
        storage->child = navmesh;
        storage->value = 1;
        navmeshValue = storage;
    } else {
        navmeshValue = 0;
    }
    FixedString navmeshText;
    BSFixedString_op_assign(&navmesh->name, BSFixedString_ctor(&navmeshText, "Find Valid Navmesh Location"));
    BSFixedString_dtor(&navmeshText);
    char navmeshLabel[260];
    FormatTextBuffer(navmeshLabel, sizeof(navmeshLabel), "ValueNode - %s", "Find Valid Navmesh Location");
    TreeBranch navmeshBranch;
    CombatBehaviorTree_AddNode(&navmeshBranch, navmeshLabel, navmeshValue);
    TreeNode* large;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d73358;
        large = storage;
    } else {
        large = 0;
    }
    ActorNode* largeValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = large;
        storage->dispatch = &DAT_142d70568;
        storage->expression = largeActor;
        largeValue = storage;
    } else {
        largeValue = 0;
    }
    FixedString largeText;
    BSFixedString_op_assign(&large->name, BSFixedString_ctor(&largeText, "Find Valid Large Actor Location"));
    BSFixedString_dtor(&largeText);
    char largeLabel[260];
    FormatTextBuffer(largeLabel, sizeof(largeLabel), "ValueNode - %s", "Find Valid Large Actor Location");
    TreeBranch largeBranch;
    CombatBehaviorTree_AddNode(&largeBranch, largeLabel, largeValue);
    TreeNode* general;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d73298;
        general = storage;
    } else {
        general = 0;
    }
    ActorNode* generalValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = general;
        storage->dispatch = &DAT_142d70568;
        storage->expression = generalActor;
        generalValue = storage;
    } else {
        generalValue = 0;
    }
    FixedString generalText;
    BSFixedString_op_assign(&general->name, BSFixedString_ctor(&generalText, "Find Valid Location"));
    BSFixedString_dtor(&generalText);
    char generalLabel[260];
    FormatTextBuffer(generalLabel, sizeof(generalLabel), "ValueNode - %s", "Find Valid Location");
    TreeBranch generalBranch;
    CombatBehaviorTree_AddNode(&generalBranch, generalLabel, generalValue);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d69c78;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeBranch* branches = CombatBehaviorTree_TreeBuilder_op_convert(&generalBranch, &largeBranch);
    branches = CombatBehaviorTree_TreeBuilder_op_convert(branches, &navmeshBranch);
    TreeBranch selectorBranch;
    TreeBranch* root = CombatBehaviorTree_TreeBuilder_op_at(CombatBehaviorTree_AddNode(&selectorBranch, "Find Valid Location Selector", selector), branches);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(root));
    selectorBranch.Release();
    generalBranch.Release();
    largeBranch.Release();
    navmeshBranch.Release();
}
}   // namespace f4m_14117ff00

// @f4 0x1411803b0
// CombatBehaviorTreeReturnToCombatArea::Initialize   combatbehaviormisc.cpp:579
namespace f4m_1411803c0 {
struct CombatBehaviorTreeNodeObject_1411803c0 {
    void* vtable;   
};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct LocalArray_1411803c0 : BSTArrayHeapAllocator {
    BSTArrayBase items;   

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142d731d8[];
extern const char DAT_142d71d78[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNodeObject_1411803c0* object);
void* CombatBehaviorTree_AddNode(LocalArray_1411803c0* array, const char* name, CombatBehaviorTreeNodeObject_1411803c0* object);
void* CombatBehaviorTree_TreeBuilder_GetNode(void* element);
void CombatBehaviorTree_CreateTree(void* target, void* element);

void CombatBehaviorTreeReturnToCombatArea_Initialize(void* target)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    CombatBehaviorTreeNodeObject_1411803c0* object =
        (CombatBehaviorTreeNodeObject_1411803c0*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
    if (object) {
        CombatBehaviorTreeNode_ctor(object);
        object->vtable = DAT_142d731d8;
    } else {
        object = 0;
    }

    LocalArray_1411803c0 array;
    void* element = CombatBehaviorTree_AddNode(&array, DAT_142d71d78, object);
    void* result = CombatBehaviorTree_TreeBuilder_GetNode(element);
    CombatBehaviorTree_CreateTree(target, result);
    array.Destroy();
}
}   // namespace f4m_1411803c0

// @f4 0x141180760
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141180770 {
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

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_3(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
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
}   // namespace f4m_141180770

// @f4 0x1411807e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1411807f0 {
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

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_4(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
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
}   // namespace f4m_1411807f0

// @f4 0x141180860
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_141180870 {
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

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_5(Cls_14115e580* self, Cls_14115e580* obj, void* arg)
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
}   // namespace f4m_141180870

// @f4 0x141180a90
// CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_141180aa0 {
uint64_t CombatPathRequest_LoadGame();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatPathRequest_LoadGame();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1c, 1, 1);
    return CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x20, arg2);
}
}   // namespace f4m_141180aa0

// @f4 0x141180af0
// CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_141180b00 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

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
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;


struct SubRecordA0
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(LoadSource* a_source);
void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
void CombatPathingSearchPolicyStandard_LoadGame(SubRecordA0* a_record, LoadSource* a_source);

class LoadedObject_141180b00;

void CombatPathRequest_LoadGame_2(LoadedObject_141180b00* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame_2, then the object pointer at +0x30, the point at +0x38 and the record at
// +0x48 from the source.
class LoadedObject_141180b00
{
public:
	void CombatPathRequestGeneric_LoadGame_2(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	NiPoint3               m_point;   // 38
	SubRecordA0            m_record;  // 48
};

void LoadedObject_141180b00::CombatPathRequestGeneric_LoadGame_2(LoadSource* a_source)
{
	CombatPathRequest_LoadGame_2(this, a_source);
	m_object = CombatObjectT_Load(a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point, 12, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&m_record, a_source);
}
}   // namespace f4m_141180b00

// @f4 0x141180b60
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_141180b70 {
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
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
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

// src: PC_PDB_2019 0x141180b70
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

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_141180b70

// @f4 0x141180d00
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141180d10 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame(void* arg) {
    CombatSharedPathT_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141180d10

// @f4 0x141180e70
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_141180e80 {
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
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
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

// src: PC_PDB_2019 0x141180e80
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

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_141180e80

// @f4 0x141181010
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141181020 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_2(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_LoadGame_2(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_2(void* arg) {
    CombatSharedPathT_LoadGame_2(this, arg);
    CombatPathRequestGeneric_LoadGame_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141181020

// @f4 0x141181180
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_141181190 {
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
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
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

// src: PC_PDB_2019 0x141181190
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

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_141181190

// @f4 0x141181310
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141181320 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_3(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_3(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141181320

// @f4 0x141181480
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::LoadGame   combatpath.inl:73
namespace f4m_141181490 {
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
    uint8_t pad00[0x08];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&ucTraversalFlags, sizeof(ucTraversalFlags), sizeof(ucTraversalFlags));
    }

    NiPoint3 GoalLocation;          // 08
    uint8_t ucTraversalFlags;       // 14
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

// src: PC_PDB_2019 0x141181490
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

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace f4m_141181490

// @f4 0x141181610
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141181620 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void CombatPathT_LoadGame_4(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::CombatPathT_LoadGame_4(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_141181620

// @f4 0x141181780
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_141181790 {
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard>::LoadGame  // src: PDB 1.10.155

struct BGSLoadGameBuffer;

struct CombatPathingGoal  // src: PDB 1.10.155
{
    float fLocation[3];
    uint8_t ucTraversalFlags;
    uint8_t pad[3];
};

struct CombatPathingRequestGeneric  // src: PDB 1.10.155
{
    uint8_t pad0[0x170];
    CombatPathingGoal GoalData;
    uint8_t SearchData[8];
};

extern "C" {
void CombatPathingRequest_LoadGame(CombatPathingRequestGeneric* self, BGSLoadGameBuffer* buffer);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t byteCount, uint32_t elementSize);
void CombatPathingSearchPolicyStandard_LoadGame(void* self, BGSLoadGameBuffer* buffer);
}

void CombatPathingRequestGeneric_LoadGame(CombatPathingRequestGeneric* this_, BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest_LoadGame(this_, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this_->GoalData.fLocation, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this_->GoalData.ucTraversalFlags, 1, 1);
    CombatPathingSearchPolicyStandard_LoadGame(&this_->SearchData, apLoadGameBuffer);
}
}   // namespace f4m_141181790

// @f4 0x1411817e0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_1411817f0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* dest, unsigned int size, unsigned int elementSize);
};

class CombatObject
{
public:
    virtual void Dummy0();
    virtual void DeleteThis();
    long refCount;      // 0x08
};

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
template <class T, class M, class S, class L> class CombatObjectT
{
public:
    static T* Load(L* buffer);
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    char data[0x20];
};

class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);
    char data[0x18];
};

class CombatPathingRequest
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    char pad[0x190 - 8];
};

template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatObject* object;       // 0x190
    char goalData[16];         // 0x198
    Search SearchData;          // 0x1a8
};

// src: PC_PDB_2019 0x1411817f0
template <class Goal, class Search>
void CombatPathingRequestGeneric<Goal, Search>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    CombatObject* loaded = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer);
    CombatObject* old = object;
    if (old != loaded)
    {
        if (loaded)
            _InterlockedIncrement(&loaded->refCount);
        object = loaded;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    apLoadGameBuffer->LoadDataEndian(goalData, 12, 4);
    SearchData.LoadGame(apLoadGameBuffer);
}

template class CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>;
}   // namespace f4m_1411817f0

// @f4 0x141181a10
// CombatState::QUnreachableTarget   combatstate.h:170
namespace f4m_141181a20 {
// src: reasoned layout from this function: a 40-byte array element
struct IndexedEntry40 {
    uint8_t unk00[0x28];
};

// src: reasoned layout from this function: an array (its data first)
struct IndexedEntryArray {
    IndexedEntry40* data;   // 00
};

// src: the function's name is not known. Returns the address of the element at the index.
IndexedEntry40* CombatState_QUnreachableTarget(IndexedEntryArray* array, uint32_t index)
{
    return &array->data[index];
}
}   // namespace f4m_141181a20

// @f4 0x141181a20
// CombatState::QUnreachableTargetCount   combatstate.h:169
namespace f4m_141181a30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int CombatState_QUnreachableTargetCount(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_141181a30

// @f4 0x141181f40
// CombatState::RemoveUnreachableTarget   combatstate.h:171
namespace f4m_141181f50 {
// A 40-byte array element.
struct ArrayEntry40
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// A BSTArray of 40-byte elements: the heap block, then the count.
struct ArrayEntry40Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void CombatState_RemoveUnreachableTarget(uint32_t a_index);
};

// Removes the element at a_index, moving the ones after it down.
void ArrayEntry40Array::CombatState_RemoveUnreachableTarget(uint32_t a_index)
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, a_index, a_index + 1, base.size - a_index - 1, sizeof(ArrayEntry40));
		--base.size;
	}
}
}   // namespace f4m_141181f50

// @f4 0x141181fd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141181fe0 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141181fe0

// @f4 0x141181ff0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141182000 {
void CombatObjectT_Save(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_4(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141182000

// @f4 0x141182010
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141182020 {
struct ValueBlock
{
	char* m_data;          // 00
	void* unk008;
	void* unk010;
	void* unk018;
	void* unk020;
	void* unk028;
	void* unk030;
	void* unk038;
	void* unk040;
	void* unk048;
	void* unk050;
	void* unk058;
	void* unk060;
	void* unk068;
	void* unk070;
	void* unk078;
	void* unk080;
	void* unk088;
	void* unk090;
	void* unk098;
	void* unk0A0;
	void* unk0A8;
	void* unk0B0;
	void* unk0B8;
	void* unk0C0;
	void* unk0C8;
	void* unk0D0;
	void* unk0D8;
	void* unk0E0;
	void* unk0E8;
	void* unk0F0;
	void* unk0F8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	unsigned int m_offset; // 120: byte offset of the value inside m_data
};

void* CombatObjectT_Save(void* a_target, void* a_value);

struct ValueHandler
{
	void* CombatBehaviorTreeNodeObjectBase_SaveGame_5(ValueBlock* a_block, void* a_target);
};

void* ValueHandler::CombatBehaviorTreeNodeObjectBase_SaveGame_5(ValueBlock* a_block, void* a_target)
{
	return CombatObjectT_Save(a_target, *reinterpret_cast<void**>(a_block->m_data + a_block->m_offset));
}
}   // namespace f4m_141182020

// @f4 0x141182030
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141182040 {
struct SavedObject;
struct SaveBuffer;
struct RecordSerializer;

struct SavedObjectPair {
    SavedObject* first;
    SavedObject* second;
};

struct ObjectRecordBuffer {
    const uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    std::aligned_storage<0x110, 8>::type writerState;
    uint32_t recordOffset;
};

void CombatObjectT_Save(SaveBuffer* buffer, const SavedObject* object);

void CombatBehaviorTreeNodeObjectBase_SaveGame_6(RecordSerializer*, const ObjectRecordBuffer* records, SaveBuffer* buffer)
{
    const auto* pair = reinterpret_cast<const SavedObjectPair*>(records->data + records->recordOffset);
    CombatObjectT_Save(buffer, pair->first);
    CombatObjectT_Save(buffer, pair->second);
}
}   // namespace f4m_141182040

// @f4 0x141182980
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_141182990 {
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

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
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

// src: PC_PDB_2019 0x141182990
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace f4m_141182990

// @f4 0x141182c30
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_141182c40 {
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

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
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

// src: PC_PDB_2019 0x141182c40
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace f4m_141182c40

// @f4 0x141182ee0
// CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_141182ef0 {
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

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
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

// src: PC_PDB_2019 0x141182ef0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace f4m_141182ef0

// @f4 0x141183190
// CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411831a0 {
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

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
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

// src: PC_PDB_2019 0x1411831a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace f4m_1411831a0

// @f4 0x141183bb0
// CombatState::SetUnreachableTarget   combatstate.h:174
namespace f4m_141183bc0 {
struct CombatPath;
struct PathQuery;
struct PathResult;

bool CombatState_ModifyUnreachableTargetDistance(CombatPath* path, const PathQuery* query, PathResult* result,
                  uint32_t options, bool allowPartial);

bool CombatState_SetUnreachableTarget(CombatPath* path, const PathQuery* query, PathResult* result, uint32_t options)
{
    return CombatState_ModifyUnreachableTargetDistance(path, query, result, options, false);
}
}   // namespace f4m_141183bc0

// @f4 0x141183bf0
// CombatPathingGoalPolicyReturnToCombatArea::Setup   combatbehaviormisc.cpp:605
namespace f4m_141183c00 {
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

uint64_t CombatPathingGoalPolicyReturnToCombatArea_Setup(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(arg1, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x168);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0x10);
    *reinterpret_cast<uint8_t*>(value6 + 0xad) = 1;
    return value6;
}
}   // namespace f4m_141183c00

// @f4 0x142abe810
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abe820 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abe820

// @f4 0x142abe860
// `dynamic initializer for 'CheckUnreachableTargetTree''   combatbehaviormisc.cpp:288
namespace f4m_142abe870 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCheckUnreachableTarget CheckUnreachableTargetTree_f;
// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const DAT_142d71cb0[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_CheckUnreachableTargetTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "CheckUnreachableTarget": dynamic initializer of the global CombatBehaviorTreeCheckUnreachableTarget
void InitCombatBehaviorTreeCheckUnreachableTarget()
{
    CombatBehaviorTree_ctor(&CheckUnreachableTargetTree_f, "CheckUnreachableTarget");
    CheckUnreachableTargetTree_f.vtable = DAT_142d71cb0;
    atexit_f(destroy_CheckUnreachableTargetTree);
}
}   // namespace f4m_142abe870

// @f4 0x142abe8f0
// `dynamic initializer for 'FindValidLocationTree''   combatbehaviormisc.cpp:748
namespace f4m_142abe900 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindValidLocation FindValidLocationTree_f;
// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const DAT_142d72198[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_FindValidLocationTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "FindValidLocation": dynamic initializer of the global CombatBehaviorTreeFindValidLocation
void InitCombatBehaviorTreeFindValidLocation()
{
    CombatBehaviorTree_ctor(&FindValidLocationTree_f, "FindValidLocation");
    FindValidLocationTree_f.vtable = DAT_142d72198;
    atexit_f(destroy_FindValidLocationTree);
}
}   // namespace f4m_142abe900

// @f4 0x142abe930
// `dynamic initializer for 'ReturnToCombatAreaTree''   combatbehaviormisc.cpp:582
namespace f4m_142abe940 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeReturnToCombatArea {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeReturnToCombatArea ReturnToCombatAreaTree_f;
// vtable of CombatBehaviorTreeReturnToCombatArea (src: RTTI)
extern const void* const DAT_142d71d70[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_ReturnToCombatAreaTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "ReturnToCombatArea": dynamic initializer of the global CombatBehaviorTreeReturnToCombatArea
void InitCombatBehaviorTreeReturnToCombatArea()
{
    CombatBehaviorTree_ctor(&ReturnToCombatAreaTree_f, "ReturnToCombatArea");
    ReturnToCombatAreaTree_f.vtable = DAT_142d71d70;
    atexit_f(destroy_ReturnToCombatAreaTree);
}
}   // namespace f4m_142abe940

// @f4 0x142abe970
// `dynamic initializer for 'autoRegisterCombatPathingRequestFindValidLocation''   combatbehaviormisc.cpp:778
namespace f4m_142abe980 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestFindValidLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_f;
extern StaticSlot DAT_145ad9b40;
extern StaticSlot DAT_145ad9b48;
extern StaticSlot DAT_145ad9b50;
extern StaticSlot DAT_145ad9b58;
extern StaticSlot DAT_145ad9b60;
extern char DAT_142d72580;
extern char DAT_142d725a0;
extern char DAT_142d725b8;
extern char DAT_142d725d8;
extern char DAT_142d725f8;
extern char DAT_142d72618;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindValidLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathingRequestFindValidLocation_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ad9b40, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ad9b48);
    autoRegisterCombatPathingRequestFindValidLocation_f.vtable = &DAT_142d72580;
    DAT_145ad9b40.vtable = &DAT_142d725a0;
    DAT_145ad9b48.vtable = &DAT_142d725b8;
    DAT_145ad9b50.vtable = &DAT_142d725d8;
    DAT_145ad9b58.vtable = &DAT_142d725f8;
    DAT_145ad9b60.vtable = &DAT_142d72618;
    atexit_f(destroy_autoRegisterCombatPathingRequestFindValidLocation);
}
}   // namespace f4m_142abe980

// @f4 0x142abea10
// `dynamic initializer for 'autoRegisterCombatPathingRequestReturnToCombatArea''   combatbehaviormisc.cpp:616
namespace f4m_142abea20 {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_2(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_2(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_2(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingRequestReturnToCombatArea();

extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_f;
extern StaticSlot DAT_145ad9af8;
extern StaticSlot DAT_145ad9b00;
extern StaticSlot DAT_145ad9b08;
extern StaticSlot DAT_145ad9b10;
extern StaticSlot DAT_145ad9b18;
extern char DAT_142d720e0;
extern char DAT_142d72100;
extern char DAT_142d72118;
extern char DAT_142d72138;
extern char DAT_142d72158;
extern char DAT_142d72178;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestReturnToCombatArea() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_2(&autoRegisterCombatPathingRequestReturnToCombatArea_f, CombatPathingRequestGeneric_GetClassType_2());
    AutoRegisterPathBuilderFactory_ctor_2(&DAT_145ad9af8, CombatPathingRequestGeneric_GetClassType_2());
    AutoRegisterCombatPathingRequestGenericPath_ctor_2(&DAT_145ad9b00);
    autoRegisterCombatPathingRequestReturnToCombatArea_f.vtable = &DAT_142d720e0;
    DAT_145ad9af8.vtable = &DAT_142d72100;
    DAT_145ad9b00.vtable = &DAT_142d72118;
    DAT_145ad9b08.vtable = &DAT_142d72138;
    DAT_145ad9b10.vtable = &DAT_142d72158;
    DAT_145ad9b18.vtable = &DAT_142d72178;
    atexit_f(destroy_autoRegisterCombatPathingRequestReturnToCombatArea);
}
}   // namespace f4m_142abea20

// @f4 0x142abeab0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abeac0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abeac0

// @f4 0x142abeb30
// `dynamic initializer for 'registerCombatDisableActionController''   combatbehaviormisc.cpp:951
namespace f4m_142abeb40 {
struct GlobalObject;
extern GlobalObject registerCombatDisableActionController_f;
void AutoRegisterCombatObject_ctor_9(GlobalObject* object);
void destroy_registerCombatDisableActionController();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatDisableActionController()
{
    AutoRegisterCombatObject_ctor_9(&registerCombatDisableActionController_f);
    return atexit_f(destroy_registerCombatDisableActionController);
}
}   // namespace f4m_142abeb40

// @f4 0x142abeb50
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abeb60 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9b84;
extern float DAT_145ad9b88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9b84 = fBS2HkScaleSC_f;
	DAT_145ad9b88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abeb60

// @f4 0x142abeb80
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abeb90 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9b74;
extern float DAT_145ad9b78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9b74 = fHk2BSScaleSC;
	DAT_145ad9b78 = fHk2BSScaleSC;
}
}   // namespace f4m_142abeb90

// @f4 0x142becbe0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142becbf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142becbf0

// @f4 0x142becbf0
// `dynamic atexit destructor for 'CheckUnreachableTargetTree''
namespace f4m_142becc00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CheckUnreachableTargetTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_CheckUnreachableTargetTree_2() { CombatBehaviorTree_dtor(&CheckUnreachableTargetTree_f); }
}   // namespace f4m_142becc00

// @f4 0x142becc00
// `dynamic atexit destructor for 'FindValidLocationTree''
namespace f4m_142becc10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FindValidLocationTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_FindValidLocationTree_2() { CombatBehaviorTree_dtor(&FindValidLocationTree_f); }
}   // namespace f4m_142becc10

// @f4 0x142becc10
// `dynamic atexit destructor for 'ReturnToCombatAreaTree''
namespace f4m_142becc20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReturnToCombatAreaTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_ReturnToCombatAreaTree_2() { CombatBehaviorTree_dtor(&ReturnToCombatAreaTree_f); }
}   // namespace f4m_142becc20

// @f4 0x142becc20
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestFindValidLocation''
namespace f4m_142becc30 {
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
extern CreatorRegistrations autoRegisterCombatPathingRequestFindValidLocation_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestFindValidLocation()
{
    autoRegisterCombatPathingRequestFindValidLocation_f.~CreatorRegistrations();
}
}   // namespace f4m_142becc30

// @f4 0x142becc60
// `dynamic atexit destructor for 'autoRegisterCombatPathingRequestReturnToCombatArea''
namespace f4m_142becc70 {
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
extern CreatorRegistrations autoRegisterCombatPathingRequestReturnToCombatArea_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingRequestReturnToCombatArea()
{
    autoRegisterCombatPathingRequestReturnToCombatArea_f.~CreatorRegistrations();
}
}   // namespace f4m_142becc70

// @f4 0x142becca0
// `dynamic atexit destructor for 'registerCombatDisableActionController''
namespace f4m_142beccb0 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations registerCombatDisableActionController_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_registerCombatDisableActionController()
{
    registerCombatDisableActionController_f.~CreatorRegistrations();
}
}   // namespace f4m_142beccb0
