#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"
#include <type_traits>
#include "TESForm.h"
#include <windows.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x1410cc4d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410cc4e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410cc4e0

// @f4 0x1410cc520
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410cc530 {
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
}   // namespace f4m_1410cc530

// @f4 0x1410cc750
// CombatAcquireObject::LoadGame   combatbehavioracquire.cpp:163
namespace f4m_1410cc760 {
void BGSLoadGameBuffer_LoadFormID(void* stream, void* object);
void BGSObjectInstance_LoadGame(void* list, void* stream, const uint32_t& count);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* data, uint32_t size, uint32_t elementSize);

// src: reasoned
struct Record_1410cc760
{
    void CombatAcquireObject_LoadGame(void* stream);

    int32_t  count;      // 0x00
    uint32_t unk04;
    uint8_t  list[0x10]; // 0x08
    float    value;      // 0x18
    float    point[3];   // 0x1C
    float    unk28;      // 0x28
};

// Writes the record to the stream.
void Record_1410cc760::CombatAcquireObject_LoadGame(void* stream)
{
    BGSLoadGameBuffer_LoadFormID(stream, this);
    BGSObjectInstance_LoadGame(list, stream, count);
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, point, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(stream, &unk28, 4, 4);
}
}   // namespace f4m_1410cc760

// @f4 0x1410ccad0
// CombatBehaviorContextAcquireObject::Update   combatbehavioracquire.cpp:232
namespace f4m_1410ccae0 {
extern "C" bool CombatBehaviorContextAcquireObject_CheckObject(void* self, void* other);
extern "C" void CombatBehaviorContext_Fail(void* self);

extern "C" void CombatBehaviorContextAcquireObject_Update(void* self)
{
    if (CombatBehaviorContextAcquireObject_CheckObject(self, self)) {
        if (CombatBehaviorContextAcquireObject_CheckObject(self, reinterpret_cast<uint8_t*>(self) + 0x30)) {
            return;
        }
    }
    CombatBehaviorContext_Fail(self);
}
}   // namespace f4m_1410ccae0

// @f4 0x1410ccfe0
// CombatBehaviorContextAcquireObject::SaveGame   combatbehavioracquire.cpp:291
namespace f4m_1410ccff0 {
extern "C" void CombatStaticBlackboard_SaveGame(void* self);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

extern "C" void CombatBehaviorContextAcquireObject_SaveGame(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CombatStaticBlackboard_SaveGame(p);
    CombatAcquireObject_SaveGame(p, arg);
    CombatAcquireObject_SaveGame(p + 0x30, arg);
    void* v = *reinterpret_cast<void**>(p + 0x60);
    CombatObjectT_Save(arg, v);
}
}   // namespace f4m_1410ccff0

// @f4 0x1410cd030
// CombatBehaviorContextAcquireObject::LoadGame   combatbehavioracquire.cpp:302
namespace f4m_1410cd040 {
uint64_t CombatStaticBlackboard_LoadGame();
uint64_t CombatAcquireObject_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410cd040_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatBehaviorContextAcquireObject_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatStaticBlackboard_LoadGame();
    CombatAcquireObject_LoadGame(arg1, arg2);
    CombatAcquireObject_LoadGame(arg1 + 0x30, arg2);
    const uint64_t callResult471 = CombatObjectT_Load(arg2);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value521 == callResult471) {
        return callResult471;
    } else {
        if (!(callResult471 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult471)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = callResult471;
        if (value521 == 0) {
            return callResult471;
        } else {
            const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
            if (atomicValue791 != 0) {
                return callResult471;
            } else {
                const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value521);
                const uint64_t callResult881 = reinterpret_cast<DispatchInterface1410cd040_58*>(value521)->Invoke();
                return callResult881;
            }
        }
    }
}
}   // namespace f4m_1410cd040

// @f4 0x1410cda60
// CombatBehaviorFindObject::SaveGame   combatbehavioracquire.cpp:863
namespace f4m_1410cda70 {
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class CombatAcquireObject;
class CombatBehaviorFindObject;
class BGSSaveGameBuffer {
    friend class CombatBehaviorFindObject;
public:
    void SaveVariableSizedValue(unsigned int);
protected:
    void ExpandBuffer(unsigned int);
};
class CombatAcquireObject {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};
class CombatBehaviorFindObject {
public:
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
};

void CombatObjectT_Save(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x1410cda70
void CombatBehaviorFindObject::SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apSaveGameBuffer;
    float v1;
    uint32_t v2;
    uint8_t *this_00;
    uint64_t v3;
    int64_t v4;

    v4 = 0;
    if (self != (uint8_t *)0x0) {
        v2 = *(uint32_t *)(self + 0x10);
    }
    else {
        v2 = 0;
    }
    ((BGSSaveGameBuffer *)((uint8_t *)a1))->SaveVariableSizedValue(v2);
    if (v2 != 0) {
        v3 = (uint64_t)v2;
        do {
            this_00 = (uint8_t *)(*(int64_t *)self + v4);
            ((CombatAcquireObject *)(this_00))->SaveGame((BGSSaveGameBuffer *)((uint8_t *)a1));
            ((CombatAcquireObject *)(this_00 + 0x30))->SaveGame((BGSSaveGameBuffer *)((uint8_t *)a1));
            v1 = *(float *)(this_00 + 0x60);
            v2 = *(int *)(a1 + 0x14) + 4;
            if (v2 > *(uint32_t *)(a1 + 0x10)) {
                ((BGSSaveGameBuffer *)((uint8_t *)a1))->ExpandBuffer(v2);
            }
            v4 = v4 + 0x68;
            *(float *)((uint64_t)*(uint32_t *)(a1 + 0x14) + *(int64_t *)(a1 + 8)) = v1;
            *(uint32_t *)(a1 + 0x14) = v2;
            v3 = v3 - 1;
        } while (v3 != 0);
    }
    CombatObjectT_Save((uint8_t *)a1,*(uint8_t **)(self + 0x18));
    return;
}
}   // namespace f4m_1410cda70

// @f4 0x1410cdb30
// CombatBehaviorFindObject::LoadGame   combatbehavioracquire.cpp:878
namespace f4m_1410cdb40 {
struct Path{virtual void Delete(unsigned);virtual void Release();long refs;};Path* CombatObjectT_Load(struct Buffer*);
struct Buffer{unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void BSTArray_SetSize(unsigned);};struct Range{float min,max;void CombatRange_LoadGame(Buffer*);};
struct Object{Array entries;Path* path;void CombatBehaviorFindObject_LoadGame(Buffer*);};
// src: PC_PDB_2019 0x1410cdb40
void Object::CombatBehaviorFindObject_LoadGame(Buffer* buffer){unsigned count=buffer->BGSLoadGameBuffer_LoadVariableSizedValue();entries.BSTArray_SetSize(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];buffer->BGSLoadGameBuffer_LoadFormID(&data.first.handle);unsigned h=data.first.handle;data.first.instance.BGSObjectInstance_LoadGame(buffer,&h);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.radius,4,4);buffer->BGSLoadGameBuffer_LoadFormID(&data.second.handle);unsigned h2=data.second.handle;data.second.instance.BGSObjectInstance_LoadGame(buffer,&h2);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.radius,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.field60,4,4);++i;}while(--remaining);}Path* loaded=CombatObjectT_Load(buffer);Path* old=path;if(old!=loaded){if(loaded)_InterlockedIncrement(&loaded->refs);path=loaded;if(old&&!_InterlockedDecrement(&old->refs))old->Release();}}
}   // namespace f4m_1410cdb40

// @f4 0x1410cfd10
// CombatBehaviorAcquireItem::SaveGame   combatbehavioracquire.cpp:995
namespace f4m_1410cfd20 {
struct Object;

struct Member8_Object
{
	char data[0x30];
};

struct Member38_Object
{
	char data[0x8];
};

struct Member40_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	Member38_Object k38;
	Member40_Object k40;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatAcquireObject_SaveGame(void*, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorAcquireItem_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatAcquireObject_SaveGame(&apThis->k8, auiArg1);
	AITimer_SaveGame(&apThis->k40, auiArg1);
	AITimer_SaveGame(&apThis->k38, auiArg1);
}
}   // namespace f4m_1410cfd20

// @f4 0x1410cfd60
// CombatBehaviorAcquireItem::LoadGame   combatbehavioracquire.cpp:1007
namespace f4m_1410cfd70 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};
class BGSSaveGameBuffer;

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

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

class TESForm;
class TBO_InstanceData;

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
struct Unknown1410cfd70RefHandle {
    uint32_t uiHandle;
};

// An object and its instance data.  src: PC_PDB_2019 BGSObjectInstance
struct BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// The object an actor goes to pick up.  src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown1410cfd70RefHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// The behavior context action base of an acquire behavior.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>)
class Unknown1410cfd70ContextAction {
};

// A behavior that picks up an item.  src: PC_PDB_2019 CombatBehaviorAcquireItem
class CombatBehaviorAcquireItem : public Unknown1410cfd70ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
};

// Reads the path, the item and both timers from a save game.  src: PC_PDB_2019 0x1410cfd70
void CombatBehaviorAcquireItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Item.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
    PickupTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1410cfd70

// @f4 0x1410d0640
// CombatBehaviorAcquireFurniture::SaveGame   combatbehavioracquire.cpp:1126
namespace f4m_1410d0650 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatAcquireObject_SaveGame(void*, unsigned __int64);

void CombatBehaviorAcquireFurniture_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatAcquireObject_SaveGame(&apThis->k10, auiArg1);
}
}   // namespace f4m_1410d0650

// @f4 0x1410d0680
// CombatBehaviorAcquireFurniture::LoadGame   combatbehavioracquire.cpp:1136
namespace f4m_1410d0690 {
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
void CombatAcquireObject_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +0x10, both set from one source by CombatBehaviorAcquireFurniture_LoadGame.
struct PointerAndMember_1410d0690
{
	NiPointer<NiRefObject> m_pointer;  // 00
	void*                  m_unk08;    // 08
	Member08               m_member;   // 10

	void CombatBehaviorAcquireFurniture_LoadGame(void* a_source);
};

void PointerAndMember_1410d0690::CombatBehaviorAcquireFurniture_LoadGame(void* a_source)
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
	CombatAcquireObject_LoadGame(&m_member, a_source);
}
}   // namespace f4m_1410d0690

// @f4 0x1410d0700
// CombatBehaviorUseTurret::Update   combatbehavioracquire.cpp:1164
namespace f4m_1410d0710 {
// src: reasoned names for the portions of the object layouts used here.
template <unsigned Size>
struct UnmappedRegion {
    UnmappedRegion<Size / 2> first;
    UnmappedRegion<Size - Size / 2> second;
};

template <>
struct UnmappedRegion<1> {
    unsigned char storage;
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result;
        result.z = z - other.z;
        result.y = y - other.y;
        result.x = x - other.x;
        return result;
    }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float GetZAngleFromVector() const;
};

struct CombatHeadingDirection {
    NiPoint3 kDirection;
    float fUnused0c;
};

class Actor;

struct ActorVirtuals {
    UnmappedRegion<0x638> precedingVirtuals;
    float (*GetHeading)(Actor* actor);
    UnmappedRegion<0x188> interveningVirtuals;
    void (*ExitFurniture)(Actor* actor);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    ActorVirtuals* virtuals;
    UnmappedRegion<0x18> formData;
    BSHandleRefObject handleRef;
    UnmappedRegion<0xa0> referenceData;
    NiPoint3 position;

    float GetHeading() { return virtuals->GetHeading(this); }
    float GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction);
    void ExitFurniture() { virtuals->ExitFurniture(this); }
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}

    void Release() const {
        if (object) {
            object->handleRef.DecRefCount();
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    explicit BSUntypedPointerHandle(uint32_t handle) : value(handle) {}
    operator bool() const { return value != 0; }
    uint32_t NativeHandle() const { return value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(uint32_t value) : Handle(value) {}
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;
extern const NiPoint3 NiPoint3_ZERO;
extern float AITimer_fTimer;
extern const float DEG_1_f;
extern SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold;
extern SettingT<GameSettingCollection> fCombatUseTurretUpdateTime;

template <class T>
struct CombatHandlePtrProxy {
    T* actor;
    BSPointerHandle<T> handle;

    CombatHandlePtrProxy(T* actor, BSPointerHandle<T> handle)
        : actor(actor), handle((actor ? BSUntypedPointerHandle_hNull : handle).NativeHandle()) {}
};

template <class T>
class CombatHandlePtr {
public:
    T* Resolve(const CombatHandlePtrProxy<T>& reference) {
        T* selectedActor = reference.actor;
        if (reference.handle) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(reference.handle, resolvedActor);
            selectedActor = resolvedActor.get();
        }
        actor = selectedActor;
        return selectedActor;
    }

    T* getResolvedActor() const { return resolvedActor.get(); }

    NiPointer<T> resolvedActor;
    T* volatile actor;
};

class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& location) const;
};

class CombatInventory {
public:
    UnmappedRegion<0x98> inventoryData;
    uint32_t itemCount;
};

class CombatController {
public:
    UnmappedRegion<0x40> controllerData;
    CombatInventory* inventory;
    CombatState* state;
    UnmappedRegion<0x18> targetingData;
    BSPointerHandle<Actor> attackerHandle;
    UnmappedRegion<0x10c> behaviorData;
    Actor* attacker;

    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtrProxy<Actor>(attacker, attackerHandle);
    }

};

class CombatBehaviorController {
public:
    UnmappedRegion<0x68> behaviorData;
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    UnmappedRegion<0x158> threadData;
    CombatBehaviorController* controller;

    CombatController* GetCombatController() const { return controller->combatController; }
    CombatState* GetCombatState() const { return GetCombatController()->state; }
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct ActionInput {
    struct Data {
        float value;

        explicit Data(float value) : value(value) {}
    };
};

class CombatAnimation {
public:
    enum ANIM {
        ANIM_EXIT_TURRET = 0x23
    };

    static bool Execute(Actor* actor, ANIM animation, ActionInput::Data data);
};

float GetAngleDelta(float angle, float heading);

inline float Actor::GetHeadingAngleTo(const NiPoint3& target, CombatHeadingDirection& direction) {
    direction.kDirection = target - position;
    return GetAngleDelta(direction.kDirection.GetZAngleFromVector(), GetHeading());
}

inline float AbsoluteAngle(float angle) {
    return angle < 0.0f ? -angle : angle;
}

class AITimer {
public:
    bool IsFinished() const { return AITimer_fTimer - startTime >= duration; }

    void Start(float interval) {
        startTime = AITimer_fTimer;
        duration = interval;
    }

private:
    float startTime;
    float duration;
};

class CombatBehaviorAction {};

class CombatBehaviorUseTurret : public CombatBehaviorAction {
public:
    void Update();

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410d0710
void CombatBehaviorUseTurret::Update() {
    if (!UpdateTimer.IsFinished()) {
        return;
    }

    const CombatHandlePtrProxy<Actor> attackerReference = CombatBehaviorController_pCurrentThread->GetCombatController()->GetAttacker();
    CombatHandlePtr<Actor> spattacker;
    Actor* attacker = spattacker.Resolve(attackerReference);
    Actor* ownedAttacker = spattacker.getResolvedActor();
    NiPoint3 targetLastSuspectedLocation = NiPoint3_ZERO;
    CombatHeadingDirection direction;

    if (!CombatBehaviorController_pCurrentThread->GetCombatState()->GetTargetLastSuspectedLocation(targetLastSuspectedLocation) ||
        AbsoluteAngle(attacker->GetHeadingAngleTo(targetLastSuspectedLocation, direction)) >
            fCombatUseTurretTargetAngleThreshold.uValue.f * DEG_1_f ||
        CombatBehaviorController_pCurrentThread->GetCombatController()->inventory->itemCount > 0) {
        if (!CombatAnimation::Execute(attacker, CombatAnimation::ANIM_EXIT_TURRET, ActionInput::Data(0.0f))) {
            attacker->ExitFurniture();
        }
        CombatBehaviorController_pCurrentThread->Ascend();
    }

    UpdateTimer.Start(fCombatUseTurretUpdateTime.uValue.f);
    if (ownedAttacker) {
        ownedAttacker->handleRef.DecRefCount();
    }
}
}   // namespace f4m_1410d0710

// @f4 0x1410d0960
// CombatAcquireSearchDebugData::CombatAcquireSearchDebugData   combatbehavioracquire.cpp:1228
namespace f4m_1410d0970 {
struct TESObjectREFR
{
    const NiPoint3& GetPosition() const
    {
        return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(this) + 0xD0);
    }
};

struct CombatTargetKey
{
    uint32_t unk00;
    uint32_t unk04;
};

extern long NiRefObject_ms_uiObjects;
extern NiPoint3 NiPoint3_ZERO;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

struct SearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// src: RTTI
class CombatAcquireSearchDebugData : public CombatObject
{
public:
    CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatTargetKey& key);

    SearchArray searches;
    NiPoint3 searcherPosition;
    NiPoint3 targetPosition;
    CombatTargetKey targetKey;
};

CombatAcquireSearchDebugData::CombatAcquireSearchDebugData(const TESObjectREFR* searcher, const TESObjectREFR* target, const CombatTargetKey& key)
{
    searches.Construct();
    searcherPosition = searcher ? searcher->GetPosition() : NiPoint3_ZERO;
    targetPosition = target ? target->GetPosition() : NiPoint3_ZERO;
    targetKey = key;
}
}   // namespace f4m_1410d0970

// @f4 0x1410d0a30
// CombatAcquireSearchDebugData::~CombatAcquireSearchDebugData   combatbehavioracquire.cpp:1233
namespace f4m_1410d0a40 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142d66910[];
void BSTArray_dtor(void* apThis);
void CombatObjectBase_dtor(Object* apThis);

void CombatAcquireSearchDebugData_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d66910;
	BSTArray_dtor(&apThis->k10);
	CombatObjectBase_dtor(apThis);
}
}   // namespace f4m_1410d0a40

// @f4 0x1410d0a60
// CombatAcquireSearchDebugData::SaveGame   combatbehavioracquire.cpp:1270
namespace f4m_1410d0a70 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_2(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatRange)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fMin;
    float fMax;
};

// src: PC_PDB_2019 (CombatAcquireObject)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x30];
};

// src: PC_PDB_2019 (CombatAcquireSearchDebugData)
class CombatAcquireSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatAcquireSearchDebugData::ObjectData)
    struct ObjectData
    {
        enum RESULT
        {
        };

        CombatAcquireObject Object;         // 00 src: reasoned name
        CombatAcquireObject BestObject;     // 30 src: reasoned name
        float fScore;                       // 60 src: reasoned name
        RESULT eResult;                     // 64 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTArray<ObjectData> ObjectDataArray;   // 10
    NiPoint3 AttackerLocation;              // 28
    NiPoint3 TargetLocation;                // 34
    CombatRange AcquireRange;               // 40
};

// src: PC_PDB_2019 0x1410d0a70
void CombatAcquireSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    const BSTArray<ObjectData>* objects = &ObjectDataArray;
    const uint32_t count = objects ? ObjectDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const ObjectData& data = (*objects)[i];
        data.Object.SaveGame(apSaveGameBuffer);
        data.BestObject.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(TargetLocation);
    AcquireRange.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1410d0a70

// @f4 0x1410d0c00
// CombatAcquireSearchDebugData::LoadGame   combatbehavioracquire.cpp:1288
namespace f4m_1410d0c10 {
struct Buffer{unsigned BGSLoadGameBuffer_LoadVariableSizedValue();void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};
struct Vec{float x,y,z;};struct Instance{void* base;void* extra;void BGSObjectInstance_LoadGame(Buffer*,unsigned*);};
struct Item{unsigned handle,unk04;Instance instance;unsigned field18;Vec position;float radius;unsigned unk2c;};struct ObjectData{Item first,second;unsigned field60,field64;};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{void BSTArray_SetSize_2(unsigned);};struct Range{float min,max;void CombatRange_LoadGame(Buffer*);};
struct Object{void* vtable;unsigned long long unk08;Array entries;Vec attacker,target;Range range;void CombatObjectT_LoadGame(Buffer*);void CombatAcquireSearchDebugData_LoadGame(Buffer*);};
// src: PC_PDB_2019 0x1410d0c10
void Object::CombatAcquireSearchDebugData_LoadGame(Buffer* buffer){CombatObjectT_LoadGame(buffer);unsigned count=buffer->BGSLoadGameBuffer_LoadVariableSizedValue();entries.BSTArray_SetSize_2(count);if(count){size_t i=0;size_t remaining=count;do{ObjectData& data=((ObjectData*)entries.data)[i];buffer->BGSLoadGameBuffer_LoadFormID(&data.first.handle);unsigned h=data.first.handle;data.first.instance.BGSObjectInstance_LoadGame(buffer,&h);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.first.radius,4,4);buffer->BGSLoadGameBuffer_LoadFormID(&data.second.handle);h=data.second.handle;data.second.instance.BGSObjectInstance_LoadGame(buffer,&h);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.field18,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.position,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.second.radius,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.field60,4,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&data.field64,4,4);++i;}while(--remaining);}buffer->BGSLoadGameBuffer_LoadDataEndian(&attacker,12,4);buffer->BGSLoadGameBuffer_LoadDataEndian(&target,12,4);range.CombatRange_LoadGame(buffer);}
}   // namespace f4m_1410d0c10

// @f4 0x1410d0db0
// CombatAcquireSearchDebugData::GetObjectType   combatbehavioracquire.cpp:1263
namespace f4m_1410d0dc0 {
extern uint32_t DAT_145ad8b74, DAT_145ad8b70;
extern const char DAT_142d66938[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetObjectType() {
    if (!(DAT_145ad8b74 & 1)) {
        DAT_145ad8b74 |= 1;
        return DAT_145ad8b70 = CombatObjectBase_GenerateClassType(DAT_142d66938);
    }
    return DAT_145ad8b70;
}
}   // namespace f4m_1410d0dc0

// @f4 0x1410d0e30
// <lambda_9b620738522600b4f0e4d0d59f29fc4d>::operator()   combatpathingrequest.h:70
namespace f4m_1410d0e40 {
struct Node_1410d0e40
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410d0e40* a_node, Node_1410d0e40* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410d0e40
{
    Node_1410d0e40* node;
};

uint32_t lambda_9b620738_op_call(NodeRef_1410d0e40* a_this, Node_1410d0e40* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410d0e40

// @f4 0x1410d0ea0
// <lambda_8e0b3fbfca1d9e52634c122efb767732>::operator()   combatpathingrequest.h:71
namespace f4m_1410d0eb0 {
struct Node_1410d0eb0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1410d0eb0* a_node, Node_1410d0eb0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1410d0eb0
{
    Node_1410d0eb0* node;
};

uint32_t lambda_8e0b3fbf_op_call(NodeRef_1410d0eb0* a_this, Node_1410d0eb0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1410d0eb0

// @f4 0x1410d0f10
// <lambda_a7480feb46768ecf106784b29eed1f2d>::operator()   combatpathingrequest.h:72
namespace f4m_1410d0f20 {
struct Node_1410d0f20 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1410d0f20)(Node_1410d0f20*, Node_1410d0f20*);
extern PredFn_1410d0f20** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_a7480feb_op_call(Node_1410d0f20** a, Node_1410d0f20* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1410d0f20* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1410d0f20

// @f4 0x1410d0f80
// <lambda_54e2f1ec6d4c3205b05611a916ce0c43>::operator()   aiprocess.h:1380
namespace f4m_1410d0f90 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_54e2f1ec_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1410d0f90

// @f4 0x1410d0fb0
// <lambda_0c94fe23b85da230077683d326517d33>::operator()   aiprocess.h:1395
namespace f4m_1410d0fc0 {
void BSTArray_Add_2(void* object);

// Releases the object held by the handle and reports success.
uint32_t lambda_0c94fe23_op_call(void** handle)
{
    BSTArray_Add_2(*handle);
    return 1;
}
}   // namespace f4m_1410d0fc0

// @f4 0x1410d22a0
// GetTurretWeapon   combatbehavioracquire.cpp:541
namespace f4m_1410d22b0 {
extern "C" void BGSObjectInstance_ctor(void* self, void* arg, uint32_t flags);

extern "C" void* GetTurretWeapon_f(void* self, void* obj)
{
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0x180);
    if (target == nullptr || *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(target) + 0x1A) != 0x2B) {
        target = nullptr;
    }
    BGSObjectInstance_ctor(self, target, 0);
    return self;
}
}   // namespace f4m_1410d22b0

// @f4 0x1410d2470
// <lambda_8f0b60fd494f8e990ba00a8049c0e0a5>::operator()   combatbehavioracquire.cpp:1086
namespace f4m_1410d2480 {
extern "C" bool PowerArmor_IsPowerArmorBattery(void* self);

extern "C" uint32_t lambda_8f0b60fd_op_call(void** self, void** keyPtr)
{
    void* key = *keyPtr;
    bool found = PowerArmor_IsPowerArmorBattery(key);
    void* value = found ? *keyPtr : nullptr;
    void** slot = static_cast<void**>(*self);
    *slot = value;
    return *static_cast<void**>(*self) == nullptr ? 1U : 0U;
}
}   // namespace f4m_1410d2480

// @f4 0x1410d24d0
// <lambda_bfa4880dba7734112c41df49679ba48a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410d24e0 {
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
bool lambda_bfa4880d_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410d24e0

// @f4 0x1410d2550
// <lambda_b374c293815da526ec1d5164de193eb6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410d2560 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b374c293_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410d2560

// @f4 0x1410d25d0
// <lambda_42959f1af280e577623e06e4c48517b1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1410d25e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_42959f1a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410d25e0

// @f4 0x1410d2660
// <lambda_4e82dc08032f1f7982f37c4d778549b8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410d2670 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4e82dc08_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410d2670

// @f4 0x1410d2680
// <lambda_4e82dc08032f1f7982f37c4d778549b8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410d2690 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4e82dc08(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410d2690

// @f4 0x1410d26d0
// <lambda_b1b0eda01923f7fbedec9e833ea0d9ea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410d26e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b1b0eda0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410d26e0

// @f4 0x1410d2720
// <lambda_b1b0eda01923f7fbedec9e833ea0d9ea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410d2730 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b1b0eda0(ManagedObject* const& object)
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
}   // namespace f4m_1410d2730

// @f4 0x1410d27a0
// <lambda_bb0e0f4feaa5202d69d3bdb592e191bc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1410d27b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb0e0f4f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410d27b0

// @f4 0x1410d27f0
// <lambda_bb0e0f4feaa5202d69d3bdb592e191bc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1410d2800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bb0e0f4f(ManagedObject* const& object)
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
}   // namespace f4m_1410d2800

// @f4 0x1410d2870
// <lambda_1a534f6c451cdcc940a529b0c718f27e>::operator()   aiprocess.h:1441
namespace f4m_1410d2880 {
struct EntryFilter1410d2880 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_1a534f6c_op_call(const EntryFilter1410d2880* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1410d2880

// @f4 0x1410d28b0
// <lambda_b26707bee9edfdef50cc6c46ac80859a>::operator()   aiprocess.h:1453
namespace f4m_1410d28c0 {
void BSTArray_Add_2(void* apArg1);

int lambda_b26707be_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1410d28c0

// @f4 0x1410d29f0
// <lambda_3305ca87458518aa31f80b0599c49100>::operator()   tesobjectrefr.h:1042
namespace f4m_1410d2a00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    void* m0;
};

unsigned char PowerArmor_IsPowerArmorBattery(__int64);

int lambda_3305ca87_op_call(Object* apArg1, Object2* apArg2)
{
    uint32_t result = 1;
    if (apArg2 != 0)
    {
        Object3* slot = apArg1->m0;
        void* form = apArg2->m8;
        uint32_t count = (uint32_t)apArg2->m0;
        slot->m0 = form;
        Object4* node = slot->m8;
        if (node != 0)
        {
            if (count < result)
                count = result;
            node->m20 = count;
        }
        Object3* value = apArg1->m0;
        Object5* value4 = apArg1->m8;
        void* chosen;
        if (PowerArmor_IsPowerArmorBattery((__int64)value->m0) != 0)
        {
            chosen = value->m0;
        }
        else
        {
            chosen = 0;
        }
        value4->m0->m0 = chosen;
        result = (value4->m0->m0 == 0);
    }
    return result;
}
}   // namespace f4m_1410d2a00

// @f4 0x1410d2aa0
// <lambda_ee113a098d64b89abe72271876a4d135>::operator()   aiprocess.h:1441
namespace f4m_1410d2ab0 {
struct Form_1410d2ab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410d2ab0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1410d2ab0** form);

struct Functor_1410d2ab0
{
    const uint8_t* formType;
    Collector_1410d2ab0** collector;

    uint32_t operator()(Form_1410d2ab0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_ee113a09_op_call(Functor_1410d2ab0* self, Form_1410d2ab0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410d2ab0

// @f4 0x1410d2b10
// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)> >::operator==<bool>   combatbehaviorexpression.h:67
namespace f4m_1410d2b20 {
// src: PC_PDB_2019 0x1410d2b20 (Game/AI/Combat/CombatBehaviorAcquire.cpp)

class __single_inheritance CombatBehaviorContextAcquireObject;

struct OpEquals;

// An expression that calls a member function of the context.
template <class Context, class Func>
class CombatBehaviorMemberFunc {
public:
    Func m_func;
};

// lhs <Op> value, with the value kept in its own 8-byte slot.
template <class Lhs, class Value, class Op>
class CombatBehaviorBinaryExpression {
public:
    struct Operand {
        union {
            Value value;
            uint64_t storage;
        };

        Operand(const Value& v) { value = v; }
    };

    CombatBehaviorBinaryExpression(Lhs lhs, const Value& value) : m_lhs(lhs), m_value(value) {}

    Lhs m_lhs;
    Operand m_value;
};

template <class T>
class CombatBehaviorExpression {
public:
    CombatBehaviorExpression(const T& expr) : m_expr(expr) {}

    template <class Value>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > operator==(const Value& arValue1);

    T m_expr;
};

template <class T>
template <class Value>
CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> > CombatBehaviorExpression<T>::operator==(const Value& arValue1)
{
    return CombatBehaviorExpression<CombatBehaviorBinaryExpression<T, Value, OpEquals> >(
        CombatBehaviorBinaryExpression<T, Value, OpEquals>(m_expr, arValue1));
}

typedef CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()> AcquireObjectFunc;

template CombatBehaviorExpression<CombatBehaviorBinaryExpression<AcquireObjectFunc, bool, OpEquals> >
CombatBehaviorExpression<AcquireObjectFunc>::operator==<bool>(const bool& arValue1);
}   // namespace f4m_1410d2b20

// @f4 0x1410d2b40
// CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)>,bool,OpEquals>::operator<unsigned int> unsigned i   combatbehaviorexpression.h:37
namespace f4m_1410d2b50 {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry_1410d2b50 {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack_1410d2b50 {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry_1410d2b50* pEntries;
        Entry_1410d2b50 kEntries[1];
    };
    Entry_1410d2b50* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef_1410d2b50 {
    Stack_1410d2b50* pStack;
    unsigned int uiIndex;
};

struct Thread_1410d2b50 {
    char pad000[0x128];
    StackRef_1410d2b50 kCurrent;
};

extern __declspec(thread) Thread_1410d2b50* CombatBehaviorController_pCurrentThread;

struct ContextObj_1410d2b50 {
    bool Get();
};

struct Expr_1410d2b50 {
    bool (ContextObj_1410d2b50::*fn)();
    bool value;
    unsigned int CombatBehaviorBinaryExpression_op_lessunsigned() const;
};

unsigned int Expr_1410d2b50::CombatBehaviorBinaryExpression_op_lessunsigned() const
{
    Thread_1410d2b50* pThread = CombatBehaviorController_pCurrentThread;
    StackRef_1410d2b50 kRef = pThread->kCurrent;
    ContextObj_1410d2b50* pObj = (ContextObj_1410d2b50*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace f4m_1410d2b50

// @f4 0x1410d2ba0
// CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)>,bool,OpEquals> >::operat   combatbehaviorexpression.h:63
namespace f4m_1410d2bb0 {
// addr: 0x1410d2b50
// src: reasoned from PC_PDB_2019 0x1410d2b50 (CombatBehaviorBinaryExpression operator unsigned int)

struct Entry_1410d2b50 {
    void* pData;
    unsigned int uiOffset;
    unsigned int pad0C;
};

struct Stack_1410d2b50 {
    char* pBase;
    void* pad08;
    unsigned int uiFlags;
    unsigned int pad14;
    union {
        Entry_1410d2b50* pEntries;
        Entry_1410d2b50 kEntries[1];
    };
    Entry_1410d2b50* GetEntries() { return (uiFlags & 0x80000000) ? kEntries : pEntries; }
};

struct StackRef_1410d2b50 {
    Stack_1410d2b50* pStack;
    unsigned int uiIndex;
};

struct Thread_1410d2b50 {
    char pad000[0x128];
    StackRef_1410d2b50 kCurrent;
};

extern __declspec(thread) Thread_1410d2b50* CombatBehaviorController_pCurrentThread;

struct ContextObj_1410d2b50 {
    bool Get();
};

struct Expr_1410d2b50 {
    bool (ContextObj_1410d2b50::*fn)();
    bool value;
    unsigned int CombatBehaviorExpression_op_lessunsigned() const;
};

unsigned int Expr_1410d2b50::CombatBehaviorExpression_op_lessunsigned() const
{
    Thread_1410d2b50* pThread = CombatBehaviorController_pCurrentThread;
    StackRef_1410d2b50 kRef = pThread->kCurrent;
    ContextObj_1410d2b50* pObj = (ContextObj_1410d2b50*)(kRef.pStack->pBase + kRef.pStack->GetEntries()[kRef.uiIndex].uiOffset);
    return (pObj->*fn)() == value;
}
}   // namespace f4m_1410d2bb0

// @f4 0x1410d2e70
// CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorContextAcquireObject::*)(void)const>::operator<CombatAcquireObject> CombatAcquireObject   combatbehaviorexpression.h:144
namespace f4m_1410d2e80 {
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

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
    uint32_t eType;
    BGSObjectInstance kObject;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

class CombatBehaviorContextAcquireObject
{
public:
    const CombatAcquireObject& GetAcquireObject() const;
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

// src: PC_PDB_2019 0x1410d2e80
template CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>::operator CombatAcquireObject() const;
}   // namespace f4m_1410d2e80

// @f4 0x1410d2f10
// CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> >::operator<bool> bool   combatbehaviorexpression.h:63
namespace f4m_1410d2f20 {
extern "C" {
    void* CombatBehaviorController_GetCurrentAttackerProcess();
}

void CombatBehaviorExpression_op_lessbool(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentAttackerProcess();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_1410d2f20

// @f4 0x1410d2f80
// CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const>::operator<bool> bool   combatbehaviorexpression.h:144
namespace f4m_1410d2f90 {
extern "C" {
    void* CombatBehaviorController_GetCurrentAttackerProcess();
}

void CombatBehaviorMemberFunc_op_lessbool(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentAttackerProcess();
    void* vtable_entry = *(void**)self;
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace f4m_1410d2f90

// @f4 0x1410d3040
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>   bstarray.inl:641
namespace f4m_1410d3050 {
// src: PC_PDB_2019 0x1410d3050

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x1410d3050
template <>
template <>
unsigned int BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR>, float>, BSScrapArrayAllocator>::Add<BSPointerHandle<TESObjectREFR>, float>(BSPointerHandle<TESObjectREFR> aP0, float aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<BSPointerHandle<TESObjectREFR>, float>));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPointerHandle<TESObjectREFR>, float>(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_1410d3050

// @f4 0x1410d30c0
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::Add<CombatAcquireObject,CombatAcquireObject,float>   bstarray.inl:653
namespace f4m_1410d30d0 {
struct RefCounted_1410d30d0 {
    virtual void unk00(uint32_t flags) = 0;
    uint32_t refCount;                    
};

struct CopyPart_1410d30d0 {
    uint64_t unk00;                       
    RefCounted_1410d30d0* owner;          
};

struct Element_1410d30d0 {
    uint32_t unk00;                       
    CopyPart_1410d30d0 part;              
    float unk18;                          
    float unk1c;                          
    float unk20;                          
    float unk24;                          
    float unk28;                          
};

struct Owner_1410d30d0 {
    BSTArrayHeapAllocator allocator;      
    BSTArrayBase base;                    
};

void BGSObjectInstance_ctor_2(CopyPart_1410d30d0* destination, const CopyPart_1410d30d0* source);

void BSTArray_ConstructItems(Owner_1410d30d0* owner, uint32_t index, uint32_t flag,
                   const Element_1410d30d0& first, const Element_1410d30d0& second,
                   float factor);

static inline void ReleaseOwner_1410d30d0(RefCounted_1410d30d0* owner)
{
    if (owner && _InterlockedDecrement(reinterpret_cast<long*>(&owner->refCount)) == 0)
        owner->unk00(1);
}

uint32_t BSTArray_Add_3(Owner_1410d30d0* array, Element_1410d30d0* firstElement,
                       Element_1410d30d0* secondElement, float factor)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 0x68);

    if (index != -1)
    {
        Element_1410d30d0 secondCopy;
        secondCopy.unk00 = secondElement->unk00;
        BGSObjectInstance_ctor_2(&secondCopy.part, &secondElement->part);
        secondCopy.unk18 = secondElement->unk18;
        secondCopy.unk1c = secondElement->unk1c;
        secondCopy.unk20 = secondElement->unk20;
        secondCopy.unk24 = secondElement->unk24;
        secondCopy.unk28 = secondElement->unk28;

        Element_1410d30d0 firstCopy;
        firstCopy.unk00 = firstElement->unk00;
        BGSObjectInstance_ctor_2(&firstCopy.part, &firstElement->part);
        firstCopy.unk18 = firstElement->unk18;
        firstCopy.unk1c = firstElement->unk1c;
        firstCopy.unk20 = firstElement->unk20;
        firstCopy.unk24 = firstElement->unk24;
        firstCopy.unk28 = firstElement->unk28;

        BSTArray_ConstructItems(array, index, 1, firstCopy, secondCopy, factor);
    }

    ReleaseOwner_1410d30d0(firstElement->part.owner);
    ReleaseOwner_1410d30d0(secondElement->part.owner);
    return index;
}
}   // namespace f4m_1410d30d0

// @f4 0x1410d32f0
// CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >   combatbehaviortree.inl:26
namespace f4m_1410d3300 {
// Fixed-size interned string used by the engine.  src: RTTI (??0BSFixedString@@QEAA@PEBD@Z)
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
};

// Conditional node produced by CombatBehaviorTree_CreateConditionalNode; the debug name is stored at offset 8.
// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode...)
struct CombatBehaviorTreeConditionalNode {
    void* vtable;
    BSFixedString name;
};

// Engine helper that formats a buffer with a printf-style format string.  src: symbol ?FormatTextBuffer@@YAHPEAD_KPEBDZZ
int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

void* CombatBehaviorTree_CreateConditionalNode(void* object, bool flag);
void BSFixedString_op_assign(BSFixedString* destination, const BSFixedString& source);
void BSFixedString_dtor(BSFixedString* str);
void CombatBehaviorTreeNode_AddChild(void* node, void* argument);
void CombatBehaviorTree_AddNode(void* owner, const char* text, void* argument);

// CombatBehaviorTreeConditionalNode::Describe - builds the debug label for a conditional
// node and stores it on the node.  src: conditional-node RTTI and the "ConditionalNode - %s"
// string literal in the executable.
void* CombatBehaviorTreeConditionalNode__Describe(void* owner, const char* text, void* conditional, void* argument)
{
    void* node = CombatBehaviorTree_CreateConditionalNode(conditional, false);

    char label[260];
    FormatTextBuffer(label, sizeof(label), "ConditionalNode - %s", text);

    auto* typedNode = reinterpret_cast<CombatBehaviorTreeConditionalNode*>(node);
    BSFixedString_op_assign(&typedNode->name, BSFixedString(label));

    // The temporary string built above is released; it occupies the slot just past the label.
    BSFixedString_dtor(reinterpret_cast<BSFixedString*>(label + 0x120));

    CombatBehaviorTreeNode_AddChild(node, argument);
    CombatBehaviorTree_AddNode(owner, text, argument);
    return owner;
}
}   // namespace f4m_1410d3300

// @f4 0x1410d33a0
// CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*   combatbehaviortree.h:72
namespace f4m_1410d33b0 {
void CombatBehaviorTree_AddValueNodeT(void* apThis);

void* CombatBehaviorTree_AddValueNode(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT(apThis);
	return apThis;
}
}   // namespace f4m_1410d33b0

// @f4 0x1410d34c0
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture>   combatbehaviorstack.inl:74
namespace f4m_1410d34d0 {
// class key unknown (no RTTI)
class CombatBehaviorAcquireFurniture {
public:
    // CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireFurniture* CombatBehaviorAcquireFurniture_ctor();

    uint8_t data[0x40];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireFurniture>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireFurniture) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireFurniture* object = reinterpret_cast<CombatBehaviorAcquireFurniture*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireFurniture_ctor();
    }
    return handle;
}
}   // namespace f4m_1410d34d0

// @f4 0x1410d3600
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem>   combatbehaviorstack.inl:74
namespace f4m_1410d3610 {
// class key unknown (no RTTI)
class CombatBehaviorAcquireItem {
public:
    // CombatBehaviorAcquireItem::CombatBehaviorAcquireItem  // src: modding community (Buffout 4 PDB)
    CombatBehaviorAcquireItem* CombatBehaviorAcquireItem_ctor();

    uint8_t data[0x48];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorAcquireItem>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorAcquireItem) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorAcquireItem* object = reinterpret_cast<CombatBehaviorAcquireItem*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorAcquireItem_ctor();
    }
    return handle;
}
}   // namespace f4m_1410d3610

// @f4 0x1410d3750
// CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>   combatbehaviorstack.inl:113
namespace f4m_1410d3760 {
struct Object;
struct Arg1;
struct Arg3;
struct Blob3;
struct Arg4;

struct Arg1;

struct Object
{
	Arg1 CombatBehaviorStack_Allocate(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4);
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);
void CombatBehaviorAcquireResource_ctor(Blob3*, unsigned __int64, unsigned int, unsigned int);

Arg1 Object::CombatBehaviorStack_Allocate(unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4)
{
	unsigned int v0 = this->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob3* v2 = (Blob3*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorAcquireResource_ctor(v2, auiArg2, apArg3->u0, apArg4->u0);
	}
	return kResult;
}
}   // namespace f4m_1410d3760

// @f4 0x1410d3840
// CombatBehaviorStack::Allocate<CombatBehaviorFindObject>   combatbehaviorstack.inl:74
namespace f4m_1410d3850 {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    BSTArrayHeapAllocator_ctor((static_cast<uint64_t>(value3) + value7));
    BSTArrayBase_ctor((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    return arg2;
}
}   // namespace f4m_1410d3850

// @f4 0x1410d38b0
// CombatBehaviorStack::Allocate<CombatBehaviorFollowPath>   combatbehaviorstack.inl:74
namespace f4m_1410d38c0 {
// class key unknown (no RTTI)
class CombatBehaviorFollowPath {
public:
    // CombatBehaviorFollowPath::CombatBehaviorFollowPath  // src: modding community (Buffout 4 PDB)
    CombatBehaviorFollowPath* CombatBehaviorFollowPath_ctor();

    uint8_t data[0x8];  // src: reasoned (the size the code reserves)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object sits on the stack.  src: reasoned
    struct Handle {
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    template <class T>
    Handle Allocate();

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// Pushes a new T (its size rounded up to 4 bytes) and returns where it is.  src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::Handle CombatBehaviorStack::Allocate<CombatBehaviorFollowPath>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorFollowPath) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    Handle handle;
    handle.stack = this;
    handle.offset = size;
    size = newSize;
    CombatBehaviorFollowPath* object = reinterpret_cast<CombatBehaviorFollowPath*>(buffer + handle.offset);
    if (object) {
        object->CombatBehaviorFollowPath_ctor();
    }
    return handle;
}
}   // namespace f4m_1410d38c0

// @f4 0x1410d39a0
// CombatBehaviorStack::Allocate<CombatBehaviorRepeat,float>   combatbehaviorstack.inl:86
namespace f4m_1410d39b0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat(float delay) : flags(3), delay(delay) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t flags;
    float delay;
    CombatTime startTime;
    CombatTime endTime;
};

// Makes room for a CombatBehaviorRepeat on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorRepeat, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorRepeat) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorRepeat(a1);
    return object;
}
}   // namespace f4m_1410d39b0

// @f4 0x1410d3a20
// CombatBehaviorStack::Allocate<CombatBehaviorUseTurret>   combatbehaviorstack.inl:74
namespace f4m_1410d3a30 {
struct ByteBuffer;
struct FloatPairHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    char* bytes;
    uint32_t capacity;
    uint32_t size;

    FloatPairHandle CombatBehaviorStack_Allocate_3();
};

struct FloatPair
{
    float first;
    float second;

    FloatPair(float firstValue, float secondValue)
        : first(firstValue), second(secondValue) {}
};

void CombatBehaviorStack_CheckBuffer(ByteBuffer* buffer, uint32_t requiredCapacity);

FloatPairHandle ByteBuffer::CombatBehaviorStack_Allocate_3()
{
    const uint32_t newSize = size + sizeof(FloatPair);
    CombatBehaviorStack_CheckBuffer(this, newSize);
    const uint32_t offset = size;
    FloatPairHandle handle = { this, offset };
    size = newSize;
    new (bytes + offset) FloatPair(-FLT_MAX, -FLT_MAX);
    return handle;
}
}   // namespace f4m_1410d3a30

// @f4 0x1410d3a80
// OpEquals::Apply<unsigned int,CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)>,bool>   combatbehaviorexpression.h:22
namespace f4m_1410d3a90 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct OpEquals {
    template<class T, class E, class V> static bool Apply(const E& arValue1, const V& arValue2);
};
// src: PC_PDB_2019 0x1410d3a90
template<>
bool OpEquals::Apply<unsigned int, CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool >(const CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>& arValue1, const bool& arValue2) {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*arValue1.Function)() == arValue2;
}
}   // namespace f4m_1410d3a90

// @f4 0x1410d3ae0
// ArrayPartitionRecursive<CombatBehaviorFindObject::ObjectData,ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1410d3af0 {
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        bool operator<(const ObjectData& other) const { return fScore < other.fScore; }
    };
};

template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value < pivot; }
};
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef CombatBehaviorFindObject::ObjectData ObjectData;
typedef ArrayQuickSortFunctor<ObjectData> ObjectOrder;

template <>
// src: PC_PDB_2019 0x1410d3af0
unsigned ArrayPartitionRecursive(BSTArray<ObjectData, BSTArrayHeapAllocator>& arArray,
                                 const ObjectOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObjectData& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObjectData)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1410d3af0

// @f4 0x1410d3c40
// ArrayQuickSortRecursive<CombatBehaviorFindObject::ObjectData,ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1410d3c50 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1410d3c50

// @f4 0x1410d3d60
// CombatUtilities::CheckDistance<CombatHandlePtr<Actor>,BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >   combatutilities.h:209
namespace f4m_1410d3d70 {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct FloatResultSubject {
    uint8_t unk00[8];
    void* object;   // 08
};

float CombatUtilities_CalculateDistanceSquared(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared(the subject's +8 object, *key) with a cleared second dword.
FloatResult CombatUtilities_CheckDistance(FloatResultSubject* subject, void* const* key)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared(subject->object, *key));
}
}   // namespace f4m_1410d3d70

// @f4 0x1410d3d90
// CombatUtilities::CheckDistance<BGSWorldLocation,BGSWorldLocation>   combatutilities.h:209
namespace f4m_1410d3da0 {
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_2(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* CombatUtilities_CheckDistance_2(TargetObject* self, void* param_rdx, void* param_r8) {
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_2(param_rdx, param_r8);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_1410d3da0

// @f4 0x1410d3dc0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>   bstarray.inl:1366
namespace f4m_1410d3dd0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
};
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTTuple<RefHandle, float> Entry;

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x1410d3dd0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<RefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, RefHandle aP0, float aP1)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0, aP1);
}
}   // namespace f4m_1410d3dd0

// @f4 0x1410d3f40
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >   combatbehaviortree.inl:178
namespace f4m_1410d3f50 {
class AIProcess {};
struct MemoryManager;
struct StringEntry;
struct BehaviorNode;

typedef bool (AIProcess::*ProcessPredicate)() const;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d67128[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    ProcessPredicate predicate;
    bool invert;
};

void CombatBehaviorTreeNode_ctor(ConditionalNode* node);

ConditionalNode* CombatBehaviorTree_CreateConditionalNode_2(const ProcessPredicate& predicate, bool invert)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ConditionalNode* node = static_cast<ConditionalNode*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = DAT_142d67128;
        const ProcessPredicate test = predicate;
        node->invert = invert;
        node->predicate = test;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d3f50

// @f4 0x1410d3fd0
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >   combatbehaviortree.inl:178
namespace f4m_1410d3fe0 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d670c8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d670c8;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d3fe0

// @f4 0x1410d4060
// CombatBehaviorTree::CreateContext<CombatBehaviorContextAcquireObject>   combatbehaviortree.inl:186
namespace f4m_1410d4070 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextAcquireObject;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Create();
}   // namespace f4m_1410d4070

// @f4 0x1410d4120
// CombatBehaviorTree::CreateObject<CombatBehaviorAcquireFurniture,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehavior   combatbehaviortree.inl:109
namespace f4m_1410d4130 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d66f48;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d66f48;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d4130

// @f4 0x1410d41a0
// CombatBehaviorTree::CreateObject<CombatBehaviorAcquireItem,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorConte   combatbehaviortree.inl:109
namespace f4m_1410d41b0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d66e88;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_2(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d66e88;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d41b0

// @f4 0x1410d4220
// CombatBehaviorTree::CreateObject<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>   combatbehaviortree.inl:130
namespace f4m_1410d4230 {
struct MemoryManager;
struct BSFixedString;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern const void* DAT_142d66d08; // virtual function table of the acquire-resource tree node

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* BSFixedString_ctor(void* destination, const BSFixedString* source);

// Tree node that acquires a combat resource: a name, a priority and flags.
struct AcquireResourceNode
{
    const void* vtable;
    uint8_t base[0x20];
    uint8_t name[8];
    int32_t priority;
    int32_t flags;
};

void CombatBehaviorTreeNode_ctor(AcquireResourceNode* node);

AcquireResourceNode* CombatBehaviorTree_CreateObject_3(const BSFixedString* name, const int32_t* priority, const int32_t* flags)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    AcquireResourceNode* node = (AcquireResourceNode*)MemoryManager_Allocate(&DAT_1438cc980, sizeof(AcquireResourceNode), 0, false);
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d66d08;
        BSFixedString_ctor(node->name, name);
        node->priority = *priority;
        node->flags = *flags;
    }
    return node;
}
}   // namespace f4m_1410d4230

// @f4 0x1410d42c0
// CombatBehaviorTree::CreateObject<CombatBehaviorFindObject>   combatbehaviortree.inl:100
namespace f4m_1410d42d0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFindObject;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::Create();
}   // namespace f4m_1410d42d0

// @f4 0x1410d4330
// CombatBehaviorTree::CreateObject<CombatBehaviorFollowPath,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,NiPointer<CombatPath> (__cdecl CombatBehaviorContextAcqui   combatbehaviortree.inl:109
namespace f4m_1410d4340 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d66dc8;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_4(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &DAT_142d66dc8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d4340

// @f4 0x1410d43b0
// CombatBehaviorTree::CreateObject<CombatBehaviorRepeat,float>   combatbehaviortree.inl:109
namespace f4m_1410d43c0 {
// CombatBehaviorTree_CreateObject_5: creates a CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> from the
// small-block pool holding the given float argument.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class CombatBehaviorRepeat;

template <class Behavior, class Arg>
class CombatBehaviorTreeNodeObject1
{
public:
    virtual ~CombatBehaviorTreeNodeObject1() {}

    void CombatBehaviorTreeNode_ctor();

    unsigned char pad08[0x20];
    Arg argument;
};

typedef CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float> BehaviorNode;

struct BehaviorNodeArgs
{
    BehaviorNode* CombatBehaviorTree_CreateObject_5();

    float argument;
};

BehaviorNode* BehaviorNodeArgs::CombatBehaviorTree_CreateObject_5()
{
    if (DAT_1438cce00.state != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    BehaviorNode* node = static_cast<BehaviorNode*>(MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false));
    if (node) {
        node->CombatBehaviorTreeNode_ctor();
        node->BehaviorNode::~CombatBehaviorTreeNodeObject1();
        node->argument = argument;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410d43c0

// @f4 0x1410d4430
// CombatBehaviorTree::CreateObject<CombatBehaviorUseTurret>   combatbehaviortree.inl:100
namespace f4m_1410d4440 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorUseTurret;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Create();
}   // namespace f4m_1410d4440

// @f4 0x1410d44a0
// CombatBehaviorStack::Deallocate<CombatBehaviorAcquireFurniture>   combatbehaviorstack.inl:138
namespace f4m_1410d44b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object5* m0; // +0x0
    Object4* m8; // +0x8
    uint8_t pad10[0x10];
    Object3* m20; // +0x20
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x40)));
    if (sub->m20 != 0)
    {
        Object3* value2 = sub->m20;
        long count0 = _InterlockedDecrement((long*)&sub->m20->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m8 != 0)
    {
        Object4* value3 = sub->m8;
        if (_InterlockedDecrement((long*)&sub->m8->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (sub->m0 != 0)
    {
        Object5* value4 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value4->vf1();
        }
    }
    apArg1->mc += -0x40;
}
}   // namespace f4m_1410d44b0

// @f4 0x1410d4520
// CombatBehaviorStack::Deallocate<CombatBehaviorAcquireItem>   combatbehaviorstack.inl:138
namespace f4m_1410d4530 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorStack_Deallocate_2(Object* apArg1)
{
    Object2* sub = (Object2*)((uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)(apArg1->mc - 0x48)));
    if (sub->m18 != 0)
    {
        Object3* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg1->mc += -0x48;
}
}   // namespace f4m_1410d4530

// @f4 0x1410d4580
// CombatBehaviorStack::Deallocate<CombatBehaviorContextAcquireObject>   combatbehaviorstack.inl:138
namespace f4m_1410d4590 {
struct AllocHeader_1410d4590
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t alignedSize;
};

struct AllocRegion_1410d4590
{
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
};

AllocHeader_1410d4590* BSTSingletonImplicit_QInstance();
void CombatBehaviorContextAcquireObject_dtor(uint8_t* address);

void CombatBehaviorStack_Deallocate_3(AllocRegion_1410d4590* region)
{
    AllocHeader_1410d4590* header = BSTSingletonImplicit_QInstance();
    uint32_t blockSize = (header->alignedSize + 3) & 0xfffffffc;
    blockSize += 0x68;
    uint32_t offset = region->size - blockSize;
    CombatBehaviorContextAcquireObject_dtor(region->base + offset);
    uint32_t aligned = (blockSize + 3) & 0xfffffffc;
    region->size -= aligned;
}
}   // namespace f4m_1410d4590

// @f4 0x1410d45c0
// CombatBehaviorStack::Deallocate<CombatBehaviorFindObject>   combatbehaviorstack.inl:138
namespace f4m_1410d45d0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Shared_1410d45d0
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

class EntryArray
{
public:
    void Clear() throw();

    char pad00[0x18];
    Shared_1410d45d0* shared;       // 0x18
};

struct Stack_1410d45d0
{
    char* data;                     // 0x00
    char pad08[4];
    uint32_t used;                  // 0x0c

    void CombatBehaviorStack_Deallocate_4();
};

void Stack_1410d45d0::CombatBehaviorStack_Deallocate_4()
{
    EntryArray* entry = (EntryArray*)(data + (used - 0x20));
    Shared_1410d45d0* s = entry->shared;
    if (s)
    {
        if (AtomicDecrement(&s->refCount) == 0)
            s->Destroy();
    }
    entry->Clear();
    used -= 0x20;
}
}   // namespace f4m_1410d45d0

// @f4 0x1410d4610
// CombatBehaviorStack::Deallocate<CombatBehaviorFollowPath>   combatbehaviorstack.inl:138
namespace f4m_1410d4620 {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_5(void* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = *(void**)self;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorFollowPath_dtor(target_ptr);
    *field_ptr -= 8;
}
}   // namespace f4m_1410d4620

// @f4 0x1410d4650
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_8f0b60fd494f8e990ba00a8049c0e0a5> >   bstarray.h:712
namespace f4m_1410d4660 {
bool PowerArmor_IsPowerArmorBattery(void* object);

struct Entry_1410d4660
{
    void* object;       // 0x00
    void* extra;        // 0x08
};

struct Result_1410d4660
{
    void* value;
};

struct EntryList_1410d4660
{
    Entry_1410d4660* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_1410d4660* begin() { return size == 0 ? 0 : data; }
    Entry_1410d4660* end() { return size == 0 ? 0 : data + size; }
};

// Finds the first entry whose object passes the check; returns 1 when none matched.
int BSTArray_ForEach(EntryList_1410d4660* list, Result_1410d4660** out)
{
    Entry_1410d4660* it = list->begin();
    Entry_1410d4660* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        void* found = PowerArmor_IsPowerArmorBattery(it->object) ? it->object : 0;
        (*out)->value = found;
        result = (*out)->value == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410d4660

// @f4 0x1410d46e0
// BGSInventoryList::ForEach<<lambda_8f0b60fd494f8e990ba00a8049c0e0a5> >   bgsinventorylist.h:151
namespace f4m_1410d46f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1410d46f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1410d46f0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1410d46f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1410d46f0 {
    explicit ReadLockGuard1410d46f0(ReadWriteLock1410d46f0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1410d46f0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1410d46f0* lock;
};

struct Collection1410d46f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1410d46f0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection1410d46f0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1410d46f0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_1410d46f0

// @f4 0x1410d4740
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<ActorUtils::ArmorRatingVisitor>   bstarray.h:688
namespace f4m_1410d4750 {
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

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    uint8_t storage[0x10];
};

namespace ActorUtils {
// Adds up the armor rating of inventory items.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitorBase {
public:
    // ActorUtils::ArmorRatingVisitorBase::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult ActorUtils_ArmorRatingVisitorBase_op_call(BGSInventoryItem& item, uint32_t stackIndex);
};

// The visitor for every stack of an item.  src: modding community (Buffout 4 PDB)
class ArmorRatingVisitor : public ArmorRatingVisitorBase {
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& item) { return ActorUtils_ArmorRatingVisitorBase_op_call(item, 0xffffffff); }
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ActorUtils::ArmorRatingVisitor>(ActorUtils::ArmorRatingVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1410d4750

// @f4 0x1410d47c0
// BGSInventoryList::ForEach<ActorUtils::ArmorRatingVisitor>   bgsinventorylist.h:147
namespace f4m_1410d47d0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1410d47d0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1410d47d0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1410d47d0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1410d47d0 {
    explicit ReadLockGuard1410d47d0(ReadWriteLock1410d47d0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1410d47d0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1410d47d0* lock;
};

struct Collection1410d47d0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1410d47d0 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection1410d47d0::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard1410d47d0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_1410d47d0

// @f4 0x1410d4810
// TESContainer::ForEachContainerObject<<lambda_0fdc3fe53db717b052c302aa8e9636c2> >   tescontainer.h:183
namespace f4m_1410d4820 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESBoundObject;
class ExtraDataList;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
template<class T>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;}};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
namespace ActorUtils { class ArmorRatingVisitorBase {public:BSContainer::ForEachResult operator()(const BGSInventoryItem&,unsigned int);}; }
struct ContainerArmorVisitor {
 BGSInventoryItem& item;ActorUtils::ArmorRatingVisitorBase& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item,~0u);
  }
  return result;
 }
};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// src: PC_PDB_2019 0x1410d4820
// src: reasoned name for the container armor visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorVisitor>(const ContainerArmorVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_1410d4820

// @f4 0x1410d48b0
// TESContainer::ForEachContainerObject<<lambda_3305ca87458518aa31f80b0599c49100> >   tescontainer.h:183
namespace f4m_1410d48c0 {
// src: PC_PDB_2019 0x1410d48c0

class TESBoundObject;

namespace BSContainer
{
	enum ForEachResult
	{
		kBreak    = 0,
		kContinue = 1
	};
}

namespace PowerArmor
{
	bool IsPowerArmorBattery(TESBoundObject const* apObject);
}

// One entry of a container: how many of it the container holds and the form itself.
class ContainerObject
{
public:
	uint32_t        level;      // 0x00
	uint32_t        unk04;      // 0x04
	TESBoundObject* object;     // 0x08
};

// The part of the owning item that keeps the stack count used by the search.
class ObjectLimit
{
public:
	uint64_t unk00;             // 0x00
	uint64_t unk08;             // 0x08
	uint64_t unk10;             // 0x10
	uint64_t unk18;             // 0x18
	uint32_t level;             // 0x20
};

// The match found so far and the item that owns it.
class FoundObjectSlot
{
public:
	TESBoundObject* object;     // 0x00
	ObjectLimit*    limit;      // 0x08
};

// What the search remembers between container entries.
struct AcquireFunctor
{
	FoundObjectSlot* pSlot;         // 0x00
	TESBoundObject*** ppFound;      // 0x08

	int operator()(ContainerObject* pObject) const
	{
		FoundObjectSlot* pSlot = this->pSlot;
		uint32_t level = pObject->level;

		pSlot->object = pObject->object;
		if (pSlot->limit)
			pSlot->limit->level = level < 1 ? 1 : level;

		FoundObjectSlot* pCallSlot = this->pSlot;
		TESBoundObject*** ppFound = this->ppFound;
		**ppFound = PowerArmor::IsPowerArmorBattery(pCallSlot->object) ? pCallSlot->object : nullptr;
		return **ppFound == nullptr;
	}
};

class TESContainer
{
public:
	uint64_t          unk00;                  // 0x00 (BaseFormComponent)
	ContainerObject** pContainerObjectsA;     // 0x08
	uint32_t          uiNumContainerObjects;  // 0x10
	uint32_t          unk14;                  // 0x14

	BSContainer::ForEachResult TESContainer_ForEachContainerObject(AcquireFunctor const& arFunc);
};

BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject(AcquireFunctor const& arFunc)
{
	BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;

	for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
	{
		ContainerObject* pObject = pContainerObjectsA[i];
		BSContainer::ForEachResult eIterResult = BSContainer::ForEachResult::kContinue;

		if (pObject)
			eIterResult = static_cast<BSContainer::ForEachResult>(arFunc(pObject));

		eResult = eIterResult;

		if (eIterResult != BSContainer::ForEachResult::kContinue)
			i = uiNumContainerObjects;
	}

	return eResult;
}
}   // namespace f4m_1410d48c0

// @f4 0x1410d4b80
// LoadedReferenceMap::ForEachRef<<lambda_0a74d5cb126e21c10c0e452131c2dd8d> >   bgsloadedreferencecollection.h:59
namespace f4m_1410d4b90 {
class LockedKeyCollection;
class KeyTable1410d4b90;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl(KeyTable1410d4b90* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable_1410d4b90(LockedKeyCollection* collection, uintptr_t key)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = key;
    KeyTable1410d4b90* table = reinterpret_cast<KeyTable1410d4b90*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace f4m_1410d4b90

// @f4 0x1410d4d10
// CombatBehaviorStack::GetObjectSize<CombatBehaviorContextAcquireObject>   combatbehaviorstack.h:97
namespace f4m_1410d4d20 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace f4m_1410d4d20

// @f4 0x1410d4d30
// CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextAcquireObject>   combatbehaviorstack.h:50
namespace f4m_1410d4d40 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x68;
    return val;
}
}   // namespace f4m_1410d4d40

// @f4 0x1410d4db0
// QuickSort<CombatBehaviorFindObject::ObjectData,ArrayQuickSortFunctor<CombatBehaviorFindObject::ObjectData>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1410d4dc0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1410d4dc0

// @f4 0x1410d4e30
// QuickSort<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>   bstarrayalg.inl:107
namespace f4m_1410d4e40 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x10.  src: reasoned name
struct SortedArray {
    char unknown000[0x10];
    uint32_t size;

    void QuickSort_2();
};

uint32_t ArrayPartitionRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive_f(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_2()
{
    SortAll(this, &Less());
}
}   // namespace f4m_1410d4e40

// @f4 0x1410d4eb0
// AutoRegisterCombatObject<CombatAcquireSearchDebugData>::AutoRegisterCombatObject<CombatAcquireSearchDebugData>   combatobject.h:106
namespace f4m_1410d4ec0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d66b20;
extern char DAT_142d66b60;
extern unsigned int DAT_145ad8b70;
extern unsigned int DAT_145ad8b74;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_2();
void BSCRC32_GenerateCRC(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145ad8b74 & 1) == 0) {
        DAT_145ad8b74 |= 1;
        DAT_145ad8b70 = CombatObjectBase_GenerateClassType("CombatAcquireSearchDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8b70;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d66b20;
    Manager* manager = &BSTSingletonImplicit_QInstance_2()->manager;
    BSCRC32_GenerateCRC(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash(manager);
    }
    object->vtable = &DAT_142d66b60;
    return object;
}
}   // namespace f4m_1410d4ec0

// @f4 0x1410d4fa0
// AutoRegisterCreator<CombatAcquireSearchDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterCreator<CombatAcquireSearchDebugData,BSTCreateFactoryManager<unsigned int,Com   bstcreatefactory.h:124
namespace f4m_1410d4fb0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410d4fb0

// @f4 0x1410d4ff0
// AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSe   bstfactory.h:205
namespace f4m_1410d5000 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_2();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_2()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1410d5000

// @f4 0x1410d5040
// BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float> >::BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float> >   bsscraparray.inl:35
namespace f4m_1410d5050 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>>: a BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>.
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace f4m_1410d5050

// @f4 0x1410d50b0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSSc   bstarray.inl:56
namespace f4m_1410d50c0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace f4m_1410d50c0

// @f4 0x1410d5120
// BSTArray<CombatAcquireSearchDebugData::ObjectData,BSTArrayHeapAllocator>::BSTArray<CombatAcquireSearchDebugData::ObjectData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410d5130 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1410d5130

// @f4 0x1410d5140
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410d5150 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410d5150

// @f4 0x1410d51a0
// CombatBehaviorContext<CombatBehaviorContextAcquireObject>::CombatBehaviorContext<CombatBehaviorContextAcquireObject>
namespace f4m_1410d51b0 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410d51b0

// @f4 0x1410d5280
// CombatBehaviorStaticBlackboard<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase>
namespace f4m_1410d5290 {
void CombatStaticBlackboard_ctor(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1410d5290

// @f4 0x1410d52a0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<Co   combatbehaviortreenode.h:224
namespace f4m_1410d52b0 {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* DAT_142d67128;

struct FUN_1410d52b0_Struct {
    void* vtable;
    uint64_t unk08[4];
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" FUN_1410d52b0_Struct* CombatBehaviorTreeConditionalNode_ctor(FUN_1410d52b0_Struct* self, uint64_t* src, uint8_t flag)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &DAT_142d67128;
    self->unk28 = *src;
    self->unk30 = flag;
    return self;
}
}   // namespace f4m_1410d52b0

// @f4 0x1410d52f0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::CombatBehav   combatbehaviortreenode.h:224
namespace f4m_1410d5300 {
// `vftable` of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
extern const unsigned char DAT_142d670c8[];

struct CombatBehaviorTreeNode;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const unsigned char* __vftable;        // 0x00
    BSFixedString Name;                    // 0x08
    CombatBehaviorTreeNode* pParent;       // 0x10
    CombatBehaviorTreeNode** pChildArray;  // 0x18
    uint32_t uiChildCount;                 // 0x20
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* pThis);

class CombatBehaviorContextAcquireObject;

// CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const>  // src: PDB 1.10.155
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatBehaviorContextAcquireObject* pThis);
};

// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> >  // src: PDB 1.10.155
struct CombatBehaviorExpression
{
    CombatBehaviorMemberFunc Value;
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
struct CombatBehaviorTreeConditionalNode : CombatBehaviorTreeNode
{
    CombatBehaviorExpression Condition;  // 0x28
    bool bFail;                          // 0x30
};

// CombatBehaviorTreeConditionalNode<...>::CombatBehaviorTreeConditionalNode<...>  // src: PDB 1.10.155
CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_2(CombatBehaviorTreeConditionalNode* pThis, const CombatBehaviorExpression* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(pThis);
    pThis->__vftable = DAT_142d670c8;
    pThis->Condition.Value = arCondition->Value;
    pThis->bFail = abFail;
    return pThis;
}
}   // namespace f4m_1410d5300

// @f4 0x1410d5340
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>
namespace f4m_1410d5350 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char DAT_142d66be8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &DAT_142d66be8;
    return object;
}
}   // namespace f4m_1410d5350

// @f4 0x1410d5370
// CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorCon   combatbehaviortreenode.h:110
namespace f4m_1410d5380 {
extern void* DAT_142d66f48[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d66f48;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410d5380

// @f4 0x1410d53b0
// CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorContextA   combatbehaviortreenode.h:110
namespace f4m_1410d53c0 {
extern void* DAT_142d66e88[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_2(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d66e88;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410d53c0

// @f4 0x1410d53f0
// CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,NiPointer<CombatPath> (__cdecl CombatBehaviorContextAcquireO   combatbehaviortreenode.h:110
namespace f4m_1410d5400 {
extern void* DAT_142d66dc8[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_3(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = DAT_142d66dc8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410d5400

// @f4 0x1410d5430
// CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,float>::CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,float>   combatbehaviortreenode.h:110
namespace f4m_1410d5440 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d66b88[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* object, const float& arg1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = DAT_142d66b88;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1410d5440

// @f4 0x1410d5470
// CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>::CombatBehaviorTreeNodeObject3<CombatBehavior   combatbehaviortreenode.h:135
namespace f4m_1410d5480 {
struct StringEntry;
struct BehaviorNode;

struct FixedString
{
    StringEntry* entry;
};

struct AcquireResourceNode
{
    const void* dispatch;
    FixedString nodeName;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

extern const char DAT_142d66d08;

void CombatBehaviorTreeNode_ctor(AcquireResourceNode* node);
void BSFixedString_ctor(FixedString* destination, const FixedString* source);

AcquireResourceNode* CombatBehaviorTreeNodeObject3_ctor(AcquireResourceNode* node, const FixedString* resourceName,
                                   const uint32_t* priority, const uint32_t* flags)
{
    CombatBehaviorTreeNode_ctor(node);
    node->dispatch = &DAT_142d66d08;
    BSFixedString_ctor(&node->resourceName, resourceName);
    node->priority = *priority;
    node->flags = *flags;
    return node;
}
}   // namespace f4m_1410d5480

// @f4 0x1410d54d0
// CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>
namespace f4m_1410d54e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66ca8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d66ca8;
    return this;
}
}   // namespace f4m_1410d54e0

// @f4 0x1410d5500
// CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>
namespace f4m_1410d5510 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67008[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d67008;
    return this;
}
}   // namespace f4m_1410d5510

// @f4 0x1410d5530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>
namespace f4m_1410d5540 {
struct DispatchObject1410d5540 { const void* dispatch; };
extern const char DAT_142d66ee8[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410d5540* self);

DispatchObject1410d5540* CombatBehaviorTreeNodeObjectBase_ctor(DispatchObject1410d5540* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d66ee8;
    return self;
}
}   // namespace f4m_1410d5540

// @f4 0x1410d5560
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>
namespace f4m_1410d5570 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66e28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_2();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_2()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d66e28;
    return this;
}
}   // namespace f4m_1410d5570

// @f4 0x1410d5590
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>
namespace f4m_1410d55a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66c48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_3();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_3()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d66c48;
    return this;
}
}   // namespace f4m_1410d55a0

// @f4 0x1410d55c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>
namespace f4m_1410d55d0 {
struct DispatchObject1410d55d0 { const void* dispatch; };
extern const char DAT_142d66d68[];
void CombatBehaviorTreeNode_ctor(DispatchObject1410d55d0* self);

DispatchObject1410d55d0* CombatBehaviorTreeNodeObjectBase_ctor_4(DispatchObject1410d55d0* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = DAT_142d66d68;
    return self;
}
}   // namespace f4m_1410d55d0

// @f4 0x1410d55f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>
namespace f4m_1410d5600 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66fa8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_5();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_5()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = DAT_142d66fa8;
    return this;
}
}   // namespace f4m_1410d5600

// @f4 0x1410d5620
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquire   combatbehaviortreenode.h:281
namespace f4m_1410d5630 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1410d5630 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d67068[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410d5630* ConstructCombatBehaviorTreeValueNodeT_1410d5630(CombatBehaviorTreeValueNodeT_1410d5630* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = DAT_142d67068;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410d5630

// @f4 0x1410d5670
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorConte   combatblackboard.inl:580
namespace f4m_1410d5680 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x68 is described by a layout.
struct LayoutData40 {
    char unk00[0x68];
    char block[1];  // 68
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1410d5680

// @f4 0x1410d56f0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBa
namespace f4m_1410d5700 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410d5700

// @f4 0x1410d5730
// CombatAcquireObject::CombatAcquireObject
namespace f4m_1410d5740 {
struct Member_FUN_1402f7bf0
{
    void BGSObjectInstance_ctor_2(const Member_FUN_1402f7bf0* other) throw();
    char pad[0x10];
};

struct Item_1410d5740
{
    uint32_t v00;
    uint32_t pad04;
    Member_FUN_1402f7bf0 member;    // 0x08
    uint32_t v18;
    uint32_t v1c;
    uint32_t v20;
    uint32_t v24;
    uint32_t v28;
};

Item_1410d5740* CombatAcquireObject_ctor(Item_1410d5740* self, const Item_1410d5740* other)
{
    self->v00 = other->v00;
    self->member.BGSObjectInstance_ctor_2(&other->member);
    self->v18 = other->v18;
    self->v1c = other->v1c;
    self->v20 = other->v20;
    self->v24 = other->v24;
    self->v28 = other->v28;
    return self;
}
}   // namespace f4m_1410d5740

// @f4 0x1410d5780
// CombatAcquireObject::CombatAcquireObject   combatbehavioracquire.h:42
namespace f4m_1410d5790 {
uint64_t BGSObjectInstance_ctor_2(uint64_t, uint64_t);

uint64_t CombatAcquireObject_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, uint64_t arg5, float arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>((arg1 + 8) - 0x8) = value1;
    BGSObjectInstance_ctor_2((arg1 + 8), arg3);
    *reinterpret_cast<float*>(arg1 + 0x18) = arg4;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value9;
    *reinterpret_cast<float*>(arg1 + 0x28) = arg6;
    return arg1;
}
}   // namespace f4m_1410d5790

// @f4 0x1410d57e0
// CombatAcquireObject::CombatAcquireObject   combatbehavioracquire.h:41
namespace f4m_1410d57f0 {
// src: PC_PDB_2019 0x1410d57f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;
class TESForm;

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f() : unk00(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiPoint3_ZERO;

class CombatAcquireObject
{
public:
    CombatAcquireObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f hRef;   // 00 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BGSObjectInstance Object;   // 08
    float fRadius;   // 18
    NiPoint3 Location;   // 1C NiPoint3
    float fAngle;   // 28
};

CombatAcquireObject::CombatAcquireObject()
    : hRef(), Object(0, 0), fRadius(-1.0f), Location(NiPoint3_ZERO), fAngle(-340282346638528859811704183484516925440.0f)
{
}
}   // namespace f4m_1410d57f0

// @f4 0x1410d5840
// CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture   combatbehavioracquire.h:157
namespace f4m_1410d5850 {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x10];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_ctor_2(void*, void*);

Object* CombatBehaviorAcquireFurniture_ctor_2(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = apArg1->u0;
	BGSObjectInstance_ctor_2(&apThis->k18, &apArg1->k8);
	apThis->u28 = apArg1->u18;
	apThis->u2c = apArg1->u1c;
	apThis->u30 = apArg1->u20;
	apThis->u34 = apArg1->u24;
	apThis->u38 = apArg1->u28;
	return apThis;
}
}   // namespace f4m_1410d5850

// @f4 0x1410d58a0
// CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture   combatbehavioracquire.h:156
namespace f4m_1410d58b0 {
struct TESForm;  // src: PDB 1.10.155

// src: PDB 1.10.155 - NiPoint3
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155 - NiPointer<T>
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
};

struct CombatPath;
struct CombatAimController;

// src: PDB 1.10.155 - BGSObjectInstance
struct BGSObjectInstance
{
    TESForm* pObject;
    void* spInstanceData;
};

// src: PDB 1.10.155 - BGSObjectInstance::BGSObjectInstance
extern "C" void BGSObjectInstance_ctor(BGSObjectInstance* apThis, void* apObject, void* apInstanceData);

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO  // src: PDB 1.10.155

// src: PDB 1.10.155 - BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155 - BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle : BSUntypedPointerHandle
{
};

// src: PDB 1.10.155 - CombatAcquireObject
struct CombatAcquireObject
{
    BSPointerHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PDB 1.10.155 - CombatBehaviorAccessors
struct CombatBehaviorAccessors
{
};

// src: PDB 1.10.155 - CombatBehavior
struct CombatBehavior : CombatBehaviorAccessors
{
};

// src: PDB 1.10.155 - CombatBehaviorAction
struct CombatBehaviorAction : CombatBehavior
{
};

// src: PDB 1.10.155 - CombatBehaviorAcquireFurniture
struct CombatBehaviorAcquireFurniture : CombatBehaviorAction
{
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;

    CombatBehaviorAcquireFurniture();
};

// CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: PDB 1.10.155
CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture()
{
    Furniture.hRef.iBits = 0;
    BGSObjectInstance_ctor(&Furniture.Object, nullptr, nullptr);
    Furniture.fRadius = -1.0f;
    Furniture.Location = NiPoint3_ZERO;
    Furniture.fAngle = -FLT_MAX;
}
}   // namespace f4m_1410d58b0

// @f4 0x1410d5910
// CombatBehaviorAcquireItem::CombatBehaviorAcquireItem   combatbehavioracquire.h:133
namespace f4m_1410d5920 {
class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

class BSPointerHandle_1410d5920
{
public:
    BSPointerHandle_1410d5920(const BSPointerHandle_1410d5920& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);
    void* pObject;
    void* spInstanceData;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

class CombatAcquireObject
{
public:
    BSPointerHandle_1410d5920 hRef;     // 0x00
    BGSObjectInstance Object;           // 0x08
    float fRadius;                      // 0x18
    NiPoint3 Location;                  // 0x1c
    float fAngle;                       // 0x28
};

class AITimer
{
public:
    AITimer() : fTimer(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fTimer;
    float fTargetTime;
};

class CombatBehaviorContextAcquireObject;

template <class T>
class CombatBehaviorContextAction {};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject& arItem);

    NiPointer<CombatPath> spPath;   // 0x00
    CombatAcquireObject Item;       // 0x08
    AITimer PickupTimer;            // 0x38
    AITimer WaitTimer;              // 0x40
};

// src: PC_PDB_2019 0x1410d5920
CombatBehaviorAcquireItem::CombatBehaviorAcquireItem(const CombatAcquireObject& arItem)
    : Item(arItem)
{
}
}   // namespace f4m_1410d5920

// @f4 0x1410d5990
// CombatBehaviorAcquireItem::CombatBehaviorAcquireItem   combatbehavioracquire.h:132
namespace f4m_1410d59a0 {
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bounds {
    void* head;
    uint32_t count;
    Sub sub;
    float scale;
    float origin[3];
    float limit0;
    uint32_t unk34;
    float limit1;
    float limit2;
    float limit3;
    float limit4;
};

extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
void BGSObjectInstance_ctor(Sub* sub, uint32_t a, uint32_t b);

Bounds* CombatBehaviorAcquireItem_ctor(Bounds* self)
{
    self->head = 0;
    self->count = 0;
    BGSObjectInstance_ctor(&self->sub, 0, 0);
    self->scale = -1.0f;
    self->origin[0] = NiPoint3_ZERO;
    self->origin[1] = DAT_145c08da4;
    self->origin[2] = DAT_145c08da8;
    self->limit0 = -3.402823466e+38f;
    self->limit1 = -3.402823466e+38f;
    self->limit2 = -3.402823466e+38f;
    self->limit3 = -3.402823466e+38f;
    self->limit4 = -3.402823466e+38f;
    return self;
}
}   // namespace f4m_1410d59a0

// @f4 0x1410d5a10
// CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject
namespace f4m_1410d5a20 {
// src: PC_PDB_2019 0x1410d5a20
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase {};
template <class T, class B> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};
template <class T> class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorContextAcquireObject();
    unsigned int uiState;              // +0x00
    BGSObjectInstance kCurrentObject;  // +0x08
    float fCurrentDistance;            // +0x18
    NiPoint3 kCurrentLocation;         // +0x1c
    float fCurrentScore;               // +0x28
    unsigned int pad2c;
    unsigned int uiCount;              // +0x30
    BGSObjectInstance kBestObject;     // +0x38
    float fBestDistance;               // +0x48
    NiPoint3 kBestLocation;            // +0x4c
    float fBestScore;                  // +0x58
    unsigned int pad5c;
    void* pTimer;                      // +0x60
};

CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject()
    : uiState(0), kCurrentObject(0, 0), fCurrentDistance(-1.0f), kCurrentLocation(NiPoint3_ZERO), fCurrentScore(-3.402823466e+38f),
      uiCount(0), kBestObject(0, 0), fBestDistance(-1.0f), kBestLocation(NiPoint3_ZERO), fBestScore(-3.402823466e+38f), pTimer(0)
{
}
}   // namespace f4m_1410d5a20

// @f4 0x1410d5ad0
// CombatBehaviorFindObject::CombatBehaviorFindObject
namespace f4m_1410d5ae0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* CombatBehaviorFindObject_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1410d5ae0

// @f4 0x1410d5b20
// CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject   combatbehavioracquire.cpp:93
namespace f4m_1410d5b30 {
class CombatBehaviorTree;
void CombatBehaviorTree_ctor(CombatBehaviorTree* tree, const char* name);

// The base of the combat behavior trees.  src: RTTI (base class of the tree built here; name reasoned)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTree {
public:
    CombatBehaviorTree(const char* name) { CombatBehaviorTree_ctor(this, name); }

    virtual void Unknown0();
};

// The behavior tree for acquiring an object.  src: RTTI
class CombatBehaviorTreeAcquireObject : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAcquireObject();

    virtual void Unknown0();
};

// src: RTTI (the vtable this constructor installs), STRING "AcquireObject"
CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject() : CombatBehaviorTree("AcquireObject")
{
}
}   // namespace f4m_1410d5b30

// @f4 0x1410d5b70
// CombatAcquireSearchDebugData::ObjectData::ObjectData   combatbehavioracquire.h:200
namespace f4m_1410d5b80 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void BGSObjectInstance_ctor(void*, int, int);

struct Data {
    int field0;
    uint8_t pad4[0x14];
    float field18;
    float field1c;
    float field20;
    float field24;
    uint32_t field28;
    uint8_t pad2c[0x4];
    uint32_t field30;
    uint8_t pad34[0x4];
    float field38;
    uint8_t pad3c[0xc];
    float field48;
    float field4c;
    float field50;
    float field54;
    uint32_t field58;
};

Data* CombatAcquireSearchDebugData_ObjectData_ctor(Data* data)
{
    data->field0 = 0;
    BGSObjectInstance_ctor((void*)((uint8_t*)data + 8), 0, 0);
    data->field18 = -1.0f;
    data->field1c = NiPoint3_ZERO;
    data->field20 = DAT_145c08da4;
    (&data->field24)[0] = DAT_145c08da8;
    data->field28 = 0xff7fffffu;
    data->field30 = 0;
    BGSObjectInstance_ctor((void*)((uint8_t*)data + 0x38), 0, 0);
    data->field48 = -1.0f;
    data->field4c = NiPoint3_ZERO;
    data->field50 = DAT_145c08da4;
    (&data->field54)[0] = DAT_145c08da8;
    data->field58 = 0xff7fffffu;
    return data;
}
}   // namespace f4m_1410d5b80

// @f4 0x1410d5c20
// CombatBehaviorFindObject::ObjectData::ObjectData   combatbehavioracquire.cpp:417
namespace f4m_1410d5c30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    float m60; // +0x60
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

void BGSObjectInstance_ctor_2(void*, void*);

void* CombatBehaviorFindObject_ObjectData_ctor(Object2* apArg1, Object* apArg2, Object3* apArg3, float apArg4)
{
    apArg1->m0 = apArg2->m0;
    BGSObjectInstance_ctor_2(&apArg1->m8, &apArg2->m8);
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m30 = apArg3->m0;
    BGSObjectInstance_ctor_2(&apArg1->m38, &apArg3->m8);
    apArg1->m48 = apArg3->m18;
    apArg1->m4c = apArg3->m1c;
    apArg1->m50 = apArg3->m20;
    apArg1->m54 = apArg3->m24;
    apArg1->m58 = apArg3->m28;
    (&apArg1->m60)[0] = apArg4;
    return apArg1;
}
}   // namespace f4m_1410d5c30

// @f4 0x1410d5cc0
// CombatBehaviorFindObject::ObjectData::ObjectData   combatbehavioracquire.cpp:415
namespace f4m_1410d5cd0 {
class TESForm;
class TBO_InstanceData;

class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
	NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

	float x;
	float y;
	float z;
};

// A shared NiPoint3 constant (no symbol yet).
extern const NiPoint3 g_145c08da0;

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
	CombatAcquireObject() :
		iType(0),
		ObjectInstance(0, 0),
		fRadius(-1.0f),
		Location(g_145c08da0),
		fPriority(-FLT_MAX)
	{
	}

	unsigned int iType;
	BGSObjectInstance ObjectInstance;
	float fRadius;
	NiPoint3 Location;
	float fPriority;
};

class CombatBehaviorFindObject
{
public:
	class ObjectData
	{
	public:
		ObjectData();

		CombatAcquireObject Object;
		CombatAcquireObject SecondaryObject;
		float fScore;
	};
};

// src: PC_PDB_2019 0x1410d5cd0
CombatBehaviorFindObject::ObjectData::ObjectData()
{
}
}   // namespace f4m_1410d5cd0

// @f4 0x1410d5da0
// BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float> >::~BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float> >
namespace f4m_1410d5db0 {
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

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1410d5db0

// @f4 0x1410d5dd0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSS   bstarray.inl:155
namespace f4m_1410d5de0 {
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
}   // namespace f4m_1410d5de0

// @f4 0x1410d5e00
// BSTArray<CombatAcquireSearchDebugData::ObjectData,BSTArrayHeapAllocator>::~BSTArray<CombatAcquireSearchDebugData::ObjectData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1410d5e10 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_dtor(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)arr + 0x10);
    BSTArrayHeapAllocator_dtor(arr);
}
}   // namespace f4m_1410d5e10

// @f4 0x1410d5e90
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::~BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1410d5ea0 {
struct RefCounted {
    void** vtable;
    long refCount;
};

struct Entry {
    RefCounted* a;
    uint8_t pad8[0x28];
    RefCounted* b;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear();
};

void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

static inline void Release(RefCounted* p)
{
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            ((void (*)(RefCounted*, int))p->vtable[0])(p, 1);
        }
    }
}

void EntryArray::Clear()
{
    if (data) {
        if (size) {
            Entry* e = (Entry*)((uint8_t*)data + 0x10);
            uint64_t n = size;
            do {
                Release(e->b);
                Release(e->a);
                e = (Entry*)((uint8_t*)e + 0x68);
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)this + 0x10);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1410d5ea0

// @f4 0x1410d5f40
// CombatBehaviorContext<CombatBehaviorContextAcquireObject>::~CombatBehaviorContext<CombatBehaviorContextAcquireObject>
namespace f4m_1410d5f50 {
// Describes one member of an object: handler with the member's offset at 0x10.
class MemberHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Apply(void* member);  // slot 4

    void* unk08;
    uint32_t offset;  // 0x10
};

// BSTArray<MemberHandler*, BSTArrayHeapAllocator>.
struct MemberHandlerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MemberHandler** items() const { return static_cast<MemberHandler**>(data); }
};

MemberHandlerArray* BSTSingletonImplicit_QInstance(char* object);

// Runs every member handler of the object's type on its member.
void CombatBehaviorContext_dtor(char* object)
{
    MemberHandlerArray* handlers = BSTSingletonImplicit_QInstance(object);
    if (handlers->size) {
        for (uint32_t i = 0; i < handlers->size; ++i) {
            MemberHandler* handler = handlers->items()[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace f4m_1410d5f50

// @f4 0x1410d5fa0
// CombatBehaviorStaticBlackboard<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase>
namespace f4m_1410d5fb0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatBehaviorStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410d5fb0

// @f4 0x1410d6070
// CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>::~CombatBehaviorTreeNodeObject3<CombatBehavio
namespace f4m_1410d6080 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);
void CombatBehaviorTreeNode_dtor(Object* obj);

void CombatBehaviorTreeNodeObject3_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace f4m_1410d6080

// @f4 0x1410d6110
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::~CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCont   combatblackboard.inl:601
namespace f4m_1410d6120 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance(void* object);

void CombatStaticBlackboard_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410d6120

// @f4 0x1410d6170
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::~CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardB
namespace f4m_1410d6180 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1410d6180

// @f4 0x1410d61d0
// CombatBehaviorAcquireFurniture::~CombatBehaviorAcquireFurniture
namespace f4m_1410d61e0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410d61e0_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410d61e0_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1410d61e0_24 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint8_t unknown10[16];
    uint64_t field20;
};

void CombatBehaviorAcquireFurniture_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field20;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface1410d61e0_24*>(value131)->Invoke(1);
        }
    }
    const uint64_t value381 = typed1->field8;
    if (!(value381 == 0)) {
        const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
        if (!(atomicValue471 != 0)) {
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface1410d61e0_38*>(value381)->Invoke();
        }
    }
    const uint64_t value591 = typed1->field0;
    if (!(value591 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value591)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1410d61e0_4c*>(value591)->Invoke();
        }
    }
}
}   // namespace f4m_1410d61e0

// @f4 0x1410d6230
// CombatBehaviorAcquireItem::~CombatBehaviorAcquireItem
namespace f4m_1410d6240 {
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

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x18 (deleted through its first virtual, the deleting destructor).
struct RefPointerPaird6240
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	uint64_t unk10;  // 10
	NiPointer<DeletedRefObject> m_second;  // 18

	void CombatBehaviorAcquireItem_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPaird6240::CombatBehaviorAcquireItem_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1410d6240

// @f4 0x1410d6280
// CombatBehaviorContextAcquireObject::~CombatBehaviorContextAcquireObject
namespace f4m_1410d6290 {
class CombatBlackboardEntry {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Destroy(void* context);

    uint64_t unk08;
    uint32_t contextOffset;
};

struct CombatBlackboardEntryArray {
    CombatBlackboardEntry** items;
    uint64_t unk08;
    uint32_t count;
};

CombatBlackboardEntryArray* BSTSingletonImplicit_QInstance();

class CombatRefObject {
public:
    virtual void DestroyThis(int flags);
    virtual void DeleteThis();

    long refCount;
};

struct CombatAcquireObject {
    uint64_t unk00;
    uint64_t unk08;
    CombatRefObject* ref;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CombatBehaviorContextAcquireObject {
    CombatAcquireObject object;
    CombatAcquireObject secondaryObject;
    CombatRefObject* path;
};

void CombatBehaviorContextAcquireObject_dtor(uint8_t* self)
{
    CombatBehaviorContextAcquireObject* context = (CombatBehaviorContextAcquireObject*)self;

    CombatRefObject* path = context->path;
    if (path != 0) {
        long remaining = _InterlockedDecrement(&path->refCount);
        if (remaining == 0)
            path->DeleteThis();
    }

    CombatRefObject* second = context->secondaryObject.ref;
    if (second != 0) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (remaining == 0)
            second->DestroyThis(1);
    }

    CombatRefObject* first = context->object.ref;
    if (first != 0) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (remaining == 0)
            first->DestroyThis(1);
    }

    CombatBlackboardEntryArray* entries = BSTSingletonImplicit_QInstance();
    uint32_t count = entries->count;
    if (count != 0) {
        for (uint32_t i = 0; i < entries->count; ++i) {
            CombatBlackboardEntry* entry = entries->items[i];
            entry->Destroy(self + entry->contextOffset);
        }
    }
}
}   // namespace f4m_1410d6290

// @f4 0x1410d6320
// CombatBehaviorFindObject::~CombatBehaviorFindObject
namespace f4m_1410d6330 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void BSTArray_dtor_3(Object* apThis);

void CombatBehaviorFindObject_dtor(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	BSTArray_dtor_3(apThis);
}
}   // namespace f4m_1410d6330

// @f4 0x1410d6370
// CombatAcquireSearchDebugData::ObjectData::~ObjectData
namespace f4m_1410d6380 {
typedef void (*FUN_VTABLE_DTOR_1410d6380)(void*, int);

struct RefCounted_1410d6380 {
    void** vtable;
    volatile long refCount;
};

struct Object_1410d6380 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1410d6380* ptr10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1410d6380* ptr40;
};

extern "C" void CombatAcquireSearchDebugData_ObjectData_dtor(Object_1410d6380* self)
{
    RefCounted_1410d6380* p40 = self->ptr40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            FUN_VTABLE_DTOR_1410d6380 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1410d6380>(p40->vtable[0]);
            dtor(p40, 1);
        }
    }
    RefCounted_1410d6380* p10 = self->ptr10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            FUN_VTABLE_DTOR_1410d6380 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1410d6380>(p10->vtable[0]);
            dtor(p10, 1);
        }
    }
}
}   // namespace f4m_1410d6380

// @f4 0x1410d63c0
// CombatBehaviorFindObject::ObjectData::~ObjectData
namespace f4m_1410d63d0 {
class RefCounted_1410d63d0
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct Holder_1410d63d0
{
    void CombatBehaviorFindObject_ObjectData_dtor();

    char pad00[0x10];
    RefCounted_1410d63d0* first;    // 0x10
    char pad18[0x28];
    RefCounted_1410d63d0* second;   // 0x40
};

void Holder_1410d63d0::CombatBehaviorFindObject_ObjectData_dtor()
{
    RefCounted_1410d63d0* a = second;
    if (a && _InterlockedDecrement((long*)&a->refCount) == 0)
        a->Destroy(1);
    RefCounted_1410d63d0* b = first;
    if (b && _InterlockedDecrement((long*)&b->refCount) == 0)
        b->Destroy(1);
}
}   // namespace f4m_1410d63d0

// @f4 0x1410d6410
// CombatAcquireObject::operator=
namespace f4m_1410d6420 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_op_assign(void*, void*);

Object* CombatAcquireObject_op_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BGSObjectInstance_op_assign(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	return apThis;
}
}   // namespace f4m_1410d6420

// @f4 0x1410d64e0
// AutoRegisterCombatObject<CombatAcquireSearchDebugData>::`scalar deleting destructor'
namespace f4m_1410d64f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAcquireSearchDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatAcquireSearchDebugData> : public AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAcquireSearchDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAcquireSearchDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAcquireSearchDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d64f0

// @f4 0x1410d6530
// AutoRegisterCreator<CombatAcquireSearchDebugData,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410d6540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAcquireSearchDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAcquireSearchDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6540

// @f4 0x1410d6580
// AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData,CombatObjectBase>,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'
namespace f4m_1410d6590 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6590

// @f4 0x1410d65d0
// BSTDerivedCreator<CombatAcquireSearchDebugData,CombatObjectBase>::`scalar deleting destructor'
namespace f4m_1410d65e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireSearchDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAcquireSearchDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d65e0

// @f4 0x1410d6620
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::`scalar deleting destructor'
namespace f4m_1410d6630 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AIProcess;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VAIProcess@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess, bool (AIProcess::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6630

// @f4 0x1410d6680
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::`scalar del
namespace f4m_1410d6690 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6690

// @f4 0x1410d66e0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::`scalar deleting destructor'
namespace f4m_1410d66f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextAcquireObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d66f0

// @f4 0x1410d6740
// CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorCon
namespace f4m_1410d6750 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireFurniture;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireFurniture@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6750

// @f4 0x1410d67a0
// CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorContextA
namespace f4m_1410d67b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAcquireObject;

class CombatBehaviorAcquireItem;

class CombatBehaviorContextAcquireObject;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorAcquireItem@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EBAAEBVCombatAcquireObject@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, const CombatAcquireObject& (CombatBehaviorContextAcquireObject::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d67b0

// @f4 0x1410d6800
// CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,NiPointer<CombatPath> (__cdecl CombatBehaviorContextAcquireO
namespace f4m_1410d6810 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

class CombatBehaviorFollowPath;

class CombatPath;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFollowPath@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA?AV?$NiPointer@VCombatPath@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFollowPath, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6810

// @f4 0x1410d6860
// CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,float>::`scalar deleting destructor'
namespace f4m_1410d6870 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorRepeat;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorRepeat@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6870

// @f4 0x1410d68c0
// CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>::`scalar deleting destructor'
namespace f4m_1410d68d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorTreeNodeObject3_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410d68d0

// @f4 0x1410d6930
// CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::`scalar deleting destructor'
namespace f4m_1410d6940 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6940

// @f4 0x1410d6990
// CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::`scalar deleting destructor'
namespace f4m_1410d69a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d69a0

// @f4 0x1410d69f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::`scalar deleting destructor'
namespace f4m_1410d6a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireFurniture@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6a00

// @f4 0x1410d6a50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::`scalar deleting destructor'
namespace f4m_1410d6a60 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAcquireItem@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6a60

// @f4 0x1410d6ab0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::`scalar deleting destructor'
namespace f4m_1410d6ac0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFindObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6ac0

// @f4 0x1410d6b10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::`scalar deleting destructor'
namespace f4m_1410d6b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFollowPath@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6b20

// @f4 0x1410d6b70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::`scalar deleting destructor'
namespace f4m_1410d6b80 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorUseTurret@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6b80

// @f4 0x1410d6bd0
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquire
namespace f4m_1410d6be0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextAcquireObject;

struct OpEquals;

template <class T0, class T1, class T2> class CombatBehaviorBinaryExpression;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410d6be0

// @f4 0x1410d6c30
// CombatAcquireSearchDebugData::`scalar deleting destructor'
namespace f4m_1410d6c40 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// vtable of CombatAcquireSearchDebugData
extern const void* const DAT_142d66910;

struct CombatAcquireSearchDebugData {
    const void* vtable;
    void* unk08;
    uint8_t searchData[1];
};

void BSTArray_dtor(void* searchData);
void CombatObjectBase_dtor(CombatAcquireSearchDebugData* debugData);

// src: RTTI (CombatAcquireSearchDebugData vtable slot 0, the scalar deleting destructor)
CombatAcquireSearchDebugData* CombatAcquireSearchDebugData_ScalarDeletingDestructor(CombatAcquireSearchDebugData* debugData,
                                                                                    uint32_t flags)
{
    debugData->vtable = &DAT_142d66910;
    BSTArray_dtor(debugData->searchData);
    CombatObjectBase_dtor(debugData);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, debugData, 0);
    }
    return debugData;
}
}   // namespace f4m_1410d6c40

// @f4 0x1410d6ca0
// CombatBehaviorAcquireFurniture::`scalar deleting destructor'
namespace f4m_1410d6cb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAcquireFurniture_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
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
}   // namespace f4m_1410d6cb0

// @f4 0x1410d6d40
// CombatBehaviorAcquireItem::`scalar deleting destructor'
namespace f4m_1410d6d50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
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

void* CombatBehaviorAcquireItem_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        Object2* value = apArg1->m18;
        long count0 = _InterlockedDecrement((long*)&apArg1->m18->m8);
        if (count0 == 0)
        {
            value->vf0(1);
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
}   // namespace f4m_1410d6d50

// @f4 0x1410d6dd0
// CombatBehaviorContextAcquireObject::`scalar deleting destructor'
namespace f4m_1410d6de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorContextAcquireObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextAcquireObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorContextAcquireObject_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410d6de0

// @f4 0x1410d6e30
// CombatBehaviorFindObject::`scalar deleting destructor'
namespace f4m_1410d6e40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTArray_dtor_3(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorFindObject_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    BSTArray_dtor_3(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410d6e40

// @f4 0x1410d6ea0
// CombatBehaviorFollowPath::`scalar deleting destructor'
namespace f4m_1410d6eb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatBehaviorFollowPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFollowPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatBehaviorFollowPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_1410d6eb0

// @f4 0x1410d6f00
// CombatAcquireSearchDebugData::ObjectData::`scalar deleting destructor'
namespace f4m_1410d6f10 {
// src: PDB 1.10.155
struct TBO_InstanceData
{
	virtual ~TBO_InstanceData();       // vtable slot 0: scalar deleting destructor
	volatile long refCount;            // 0x08
};

// src: PDB 1.10.155
struct CombatAcquireSearchDebugData_ObjectData
{
	unsigned char pad00[0x10];             // 0x00
	TBO_InstanceData* pObjectData;         // 0x10 instance data of the primary object
	unsigned char pad18[0x28];             // 0x18
	TBO_InstanceData* pSecondaryData;      // 0x40 instance data of the secondary object
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* pBuffer, unsigned* puiInitFence);
extern void MemoryManager_Deallocate(void* pBuffer, void* pMemory, bool bAligned);

// CombatAcquireSearchDebugData::ObjectData::`scalar deleting destructor'  // src: PDB 1.10.155
CombatAcquireSearchDebugData_ObjectData* CombatAcquireSearchDebugData_ObjectData_scalar_deleting_destructor(CombatAcquireSearchDebugData_ObjectData* pObjectData, int uiFlags)
{
	TBO_InstanceData* pInstanceData = pObjectData->pSecondaryData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	pInstanceData = pObjectData->pObjectData;
	if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
		delete pInstanceData;

	if ((uiFlags & 1) != 0)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(DAT_1438cc980, pObjectData, false);
	}
	return pObjectData;
}
}   // namespace f4m_1410d6f10

// @f4 0x1410d6f90
// CombatBehaviorFindObject::ObjectData::`scalar deleting destructor'
namespace f4m_1410d6fa0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1410d6f10 {
    void** vtable;
    volatile long refCount;
};

struct FUN_1410d6f10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1410d6f10* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    RefCounted_1410d6f10* unk40;
};

extern "C" FUN_1410d6f10_Struct* CombatBehaviorFindObject_ObjectData_scalar_deleting_destructor(FUN_1410d6f10_Struct* self, uint32_t flags)
{
    RefCounted_1410d6f10* p40 = self->unk40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_1410d6f10*, int)>(p40->vtable[0])(p40, 1);
        }
    }
    RefCounted_1410d6f10* p10 = self->unk10;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_1410d6f10*, int)>(p10->vtable[0])(p10, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1410d6fa0

// @f4 0x1410d7020
// CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Abort   combatbehaviorcontext.inl:23
namespace f4m_1410d7030 {
class CombatBehaviorContextAcquireObject;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410d7030
template <> void CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Abort() {
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace f4m_1410d7030

// @f4 0x1410d7090
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Abort   combatbehaviortreenode.inl:287
namespace f4m_1410d70a0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d70a0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d70a0 {
    void CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410d70a0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d70a0::CombatBehaviorTreeCreateContextNode_Abort(BehaviorThread1410d70a0* thread)
{
    CombatBehaviorContext_Abort(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d70a0

// @f4 0x1410d70a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410d70b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410d70b0

// @f4 0x1410d70d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410d70e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410d70e0

// @f4 0x1410d7100
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410d7110 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410d7110

// @f4 0x1410d7130
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410d7140 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410d7140

// @f4 0x1410d7160
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Abort   combatbehaviortreenode.inl:48
namespace f4m_1410d7170 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410d7170

// @f4 0x1410d7190
// BSTArray<float,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1410d71a0 {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_Add_4(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_1410d71a0

// @f4 0x1410d71f0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410d7200 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace f4m_1410d7200

// @f4 0x1410d7230
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1410d7240 {
struct CombatBehaviorFindObject_ObjectData;  // CombatBehaviorFindObject::ObjectData

// BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>
struct CombatBehaviorFindObject_ObjectDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorFindObject_ObjectDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CombatBehaviorFindObject::ObjectData) */);
}
}   // namespace f4m_1410d7240

// @f4 0x1410d7280
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1410d7290 {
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
}   // namespace f4m_1410d7290

// @f4 0x1410d72b0
// BSTArray<CombatAcquireSearchDebugData::ObjectData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1410d72c0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_Clear_2(EntryArray* arr, uint8_t flag)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        if (flag) {
            arr->Deallocate();
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1410d72c0

// @f4 0x1410d7350
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1410d7360 {
inline long AtomicDecrement(volatile long* v) { return _InterlockedDecrement(v); }

class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long m_uiRefCount;
};

namespace CombatBehaviorFindObject
{
    struct ObjectData
    {
        char pad00[0x10];
        NiRefObject* first;       // 0x10
        char pad18[0x28];
        NiRefObject* second;      // 0x40
        char pad48[0x20];
    };
}

template <class T, class A> class BSTArray;

template <>
class BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x1410d7360
void BSTArray<CombatBehaviorFindObject::ObjectData, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
    CombatBehaviorFindObject::ObjectData* items = (CombatBehaviorFindObject::ObjectData*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            CombatBehaviorFindObject::ObjectData* it = items;
            do
            {
                NiRefObject* b = it->second;
                if (b && AtomicDecrement(&b->m_uiRefCount) == 0)
                    b->DeleteThis(1);
                NiRefObject* a = it->first;
                if (a && AtomicDecrement(&a->m_uiRefCount) == 0)
                    a->DeleteThis(1);
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_1410d7360

// @f4 0x1410d73f0
// CombatAcquireObject::Clear   combatbehavioracquire.h:53
namespace f4m_1410d7400 {
// src: PC_PDB_2019 0x1410d7400 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t BSUntypedPointerHandle_hNull;
uint8_t* BGSObjectInstance_op_assign(uint8_t*, uint8_t*);
void BGSObjectInstance_ctor(uint8_t*, uint8_t*, uint8_t*);

void CombatAcquireObject_Clear(uint8_t* self)
{
    uint64_t l18[2];
    uint64_t t0;
    int32_t r1;
    *(uint32_t*)(self) = BSUntypedPointerHandle_hNull;
    BGSObjectInstance_ctor(((uint8_t*)l18), 0, 0);
    BGSObjectInstance_op_assign((self + 0x8), ((uint8_t*)l18));
    t0 = *(uint64_t*)((uint8_t*)l18 + 0x8);
    if ((t0 != (uint64_t)0)) {
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    *(uint32_t*)(self + 0x18) = 0xbf800000u;
    *(float*)(self + 0x1c) = NiPoint3_ZERO;
    *(float*)(self + 0x20) = DAT_145c08da4;
    *(float*)(self + 0x24) = DAT_145c08da8;
    ((uint32_t*)(self + 0x28))[0] = 0xff7fffffu;
}
}   // namespace f4m_1410d7400

// @f4 0x1410d7790
// BSTDerivedCreator<CombatAcquireSearchDebugData,CombatObjectBase>::Destroy   bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1410d77a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1410d77a0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410d77b0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1410d77c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1410d77c0

// @f4 0x1410d77c0
// BSTArray<CombatAcquireSearchDebugData::ObjectData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1410d77d0 {
class Object_1410d77d0
{
public:
    virtual void* Delete(uint32_t flags);
    long refCount;      // 0x08
};

struct Ref_1410d77d0
{
    Object_1410d77d0* p;
    ~Ref_1410d77d0() throw()
    {
        Object_1410d77d0* o = p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Delete(1);
    }
};

struct Elem_1410d77d0
{
    char pad0[0x10];
    Ref_1410d77d0 a;        // 0x10
    char pad18[0x28];
    Ref_1410d77d0 b;        // 0x40
    char pad48[0x20];
};

struct Array_1410d77d0
{
    Elem_1410d77d0* data;

    void BSTArray_DestructItems_2(uint32_t first, uint32_t count);
};

void Array_1410d77d0::BSTArray_DestructItems_2(uint32_t first, uint32_t count)
{
    Elem_1410d77d0* e = data + first;
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Elem_1410d77d0();
}
}   // namespace f4m_1410d77d0

// @f4 0x1410d7830
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1410d7840 {
struct RefObject_1410d7840
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr_1410d7840
{
    RefObject_1410d7840* object;
    ~Ptr_1410d7840() throw()
    {
        RefObject_1410d7840* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Element_1410d7840
{
    char pad00[0x10];
    Ptr_1410d7840 first;        // 0x10
    char pad18[0x40 - 0x18];
    Ptr_1410d7840 second;       // 0x40
    char pad48[0x68 - 0x48];
};

struct Array_1410d7840
{
    Element_1410d7840* data;    // 0x00
};

void BSTArray_DestructItems_3(Array_1410d7840* array, uint32_t first, uint32_t count)
{
    Element_1410d7840* element = &array->data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element_1410d7840();
}
}   // namespace f4m_1410d7840

// @f4 0x1410d78a0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_1410d78b0 {
extern "C" void* CombatBehaviorController_GetCurrentAttackerProcess(void* self);
extern "C" void CombatBehaviorThread_Descend(void* self, int value);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct Cls_1410d78b0 {
    uint8_t unk00[0x28];
    bool (__fastcall* fn28)(void*);
    uint8_t unk30;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter(Cls_1410d78b0* self, void* arg)
{
    void* r = CombatBehaviorController_GetCurrentAttackerProcess(self);
    if (self->fn28(r)) {
        CombatBehaviorThread_Descend(arg, 0);
        return;
    }
    if (self->unk30 != 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x148) = 1;
    }
    CombatBehaviorThread_Ascend(arg);
}
}   // namespace f4m_1410d78b0

// @f4 0x1410d7900
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::Enter   combatbehaviortreenode.inl:214
namespace f4m_1410d7910 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_2(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace f4m_1410d7910

// @f4 0x1410d7a20
// CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireFurniture,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorCon   combatbehaviortreenode.inl:107
namespace f4m_1410d7a30 {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct ScratchFrameStack {
    uint8_t* data;        // 00
    uint8_t unk08[0x118];
    uint32_t frame;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value CombatBehaviorStack_Allocate_4 fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void CombatBehaviorStack_Allocate_4(ScratchFrameStack* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void CombatBehaviorAcquireFurniture_Enter(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// CombatBehaviorAcquireFurniture_Enter on the current frame.
void CombatBehaviorTreeNodeObject1_Enter(ScratchFrameOwner* owner, ScratchFrameStack* stack)
{
    {
        ScratchValue16 scratch;
        CombatBehaviorStack_Allocate_4(stack, &scratch, owner->part);
    }
    CombatBehaviorAcquireFurniture_Enter(stack->data + stack->frame);
}
}   // namespace f4m_1410d7a30

// @f4 0x1410d7a50
// CombatBehaviorTreeNodeObject1<CombatBehaviorAcquireItem,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,CombatAcquireObject const & (__cdecl CombatBehaviorContextA   combatbehaviortreenode.inl:107
namespace f4m_1410d7a60 {
// src: reasoned layout from this function: the behavior stack (byte data first; the frame offset at +0x120)
struct ScratchFrameStack {
    uint8_t* data;        // 00
    uint8_t unk08[0x118];
    uint32_t frame;       // 120
};

// src: reasoned layout from this function: the owner (the part read at +0x28)
struct ScratchFrameOwner {
    uint8_t unk00[0x28];
    uint8_t part[8];   // 28
};

// src: reasoned layout from this function: the 16-byte scratch value CombatBehaviorStack_Allocate_5 fills
struct ScratchValue16 {
    uint64_t first;    // 00
    uint64_t second;   // 08
};

void CombatBehaviorStack_Allocate_5(ScratchFrameStack* stack, ScratchValue16* scratch, void* part);   // reads the part into the scratch value
void CombatBehaviorAcquireItem_Enter(void* frame);                                                     // works on the current frame

// src: the function's name is not known. Reads the owner's +0x28 part through the stack into a scratch value, then runs
// CombatBehaviorAcquireItem_Enter on the current frame.
void CombatBehaviorTreeNodeObject1_Enter_2(ScratchFrameOwner* owner, ScratchFrameStack* stack)
{
    {
        ScratchValue16 scratch;
        CombatBehaviorStack_Allocate_5(stack, &scratch, owner->part);
    }
    CombatBehaviorAcquireItem_Enter(stack->data + stack->frame);
}
}   // namespace f4m_1410d7a60

// @f4 0x1410d7b10
// CombatBehaviorTreeNodeObject1<CombatBehaviorRepeat,float>::Enter   combatbehaviortreenode.inl:107
namespace f4m_1410d7b20 {
struct Range_1410d7b20
{
    Range_1410d7b20() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
    float lo, hi;
};

struct CombatBehaviorRepeat
{
    CombatBehaviorRepeat(float limit) throw() : state(3), limit(limit) {}
    uint32_t state; float limit; Range_1410d7b20 range;
};

struct BehaviorStack_1410d7b20
{
    char* data;                 // 0x000
    uint32_t pad08;
    uint32_t top;               // 0x00C
};

struct RepeatNode_1410d7b20
{
    void* vtable;               // 0x00
    char pad08[0x28 - 0x8];
    float limit;                // 0x28
};

struct CombatThreadData_1410d7b20
{
    char pad000[0x8f0];
    void* current;              // 0x8f0
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;

void CombatBehaviorStack_CheckBuffer(BehaviorStack_1410d7b20* stack, uint32_t size);
void CombatBehaviorThread_Descend(void* context, void* arg);

void CombatBehaviorTreeNodeObject1_Enter_3(RepeatNode_1410d7b20* node, BehaviorStack_1410d7b20* stack)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorRepeat);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorRepeat(node->limit);
    CombatBehaviorThread_Descend(CombatBehaviorController_pCurrentThread, 0);
}
}   // namespace f4m_1410d7b20

// @f4 0x1410d7ba0
// CombatBehaviorTreeNodeObject3<CombatBehaviorAcquireResource,BSFixedString,enum CombatBehaviorResource::PRIORITY,enum CombatBehaviorAcquireResource::FLAGS>::Enter   combatbehaviortreenode.inl:131
namespace f4m_1410d7bb0 {
struct FixedString
{
    const void* entry;
};

struct ResourceAcquisition
{
    void* resource;
    uint32_t priority;
    uint32_t flags;
    void* reservation;
};

struct BehaviorBuffer;
void CombatBehaviorStack_CheckBuffer(BehaviorBuffer* buffer, uint32_t requiredSize);
ResourceAcquisition* CombatBehaviorAcquireResource_ctor(ResourceAcquisition* record, const FixedString& resourceName,
                                   uint32_t priority, uint32_t flags);
void CombatBehaviorAcquireResource_Enter(ResourceAcquisition* record);

struct BehaviorBuffer
{
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;
    std::aligned_storage<0x108, 8>::type writerState;
    uint32_t recordCount;
    uint32_t recordOffset;
    uint32_t activeResourceOffset;

    ResourceAcquisition* AppendResource()
    {
        const uint32_t newSize = size + sizeof(ResourceAcquisition);
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<ResourceAcquisition*>(data + offset);
    }
};

struct AcquireResourceNode
{
    std::aligned_storage<0x28, 8>::type nodeState;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

void CombatBehaviorTreeNodeObject3_Enter(const AcquireResourceNode* node, BehaviorBuffer* buffer)
{
    ResourceAcquisition* record = buffer->AppendResource();
    if (record)
        CombatBehaviorAcquireResource_ctor(record, node->resourceName, node->priority, node->flags);

    CombatBehaviorAcquireResource_Enter(reinterpret_cast<ResourceAcquisition*>(buffer->data + buffer->activeResourceOffset));
}
}   // namespace f4m_1410d7bb0

// @f4 0x1410d7c00
// CombatBehaviorTreeNodeObject<CombatBehaviorFindObject>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410d7c10 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void CombatBehaviorFindObject_Enter(void* self);

struct Cls_1410d7c10 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter(void* self, Cls_1410d7c10* obj)
{
    uint32_t old = obj->offset0c;
    uint32_t newOffset = old + 0x20;
    CombatBehaviorStack_CheckBuffer(obj, newOffset);
    uint32_t prev = obj->offset0c;
    obj->offset0c = newOffset;
    uint8_t* p = obj->data + prev;
    if (p != nullptr) {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    void* target = obj->data + obj->offset120;
    CombatBehaviorFindObject_Enter(target);
}
}   // namespace f4m_1410d7c10

// @f4 0x1410d7c60
// CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Enter   combatbehaviortreenode.inl:95
namespace f4m_1410d7c70 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;
// The value of a game setting.  src: reasoned (.data, a setting's value at +8)
extern float DAT_143724c68;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct CombatTimer {
    CombatTimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that uses a turret.  src: RTTI (name); layout src: reasoned (one timer)
class CombatBehaviorUseTurret {
public:
    // Starts the turret timer.  src: reasoned
    void Enter() { timer.Start(DAT_143724c68); }

    CombatTimer timer;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorUseTurret>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorUseTurret))) CombatBehaviorUseTurret;
    thread->GetObject<CombatBehaviorUseTurret>()->Enter();
}
}   // namespace f4m_1410d7c70

// @f4 0x1410d7cd0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1410d7ce0 {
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

// An object a combat actor tries to pick up.  src: RTTI (name); layout src: reasoned (0x30 bytes)
struct CombatAcquireObject {
    uint8_t pad000[0x30];
};

// The context CombatBehaviorContextAcquireObject behaviors run in.  src: RTTI
class CombatBehaviorContextAcquireObject {
public:
    // CombatBehaviorContextAcquireObject::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextAcquireObject_Enter();
    void Enter() { CombatBehaviorContextAcquireObject_Enter(); }

    // CombatBehaviorContextAcquireObject::CheckObject(CombatAcquireObject&)  // src: modding community (Buffout 4 PDB)
    bool CombatBehaviorContextAcquireObject_CheckObject(CombatAcquireObject& object);
    // CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Fail(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContext_Fail();

    // Fails when either object can no longer be acquired.  src: reasoned
    void Update()
    {
        if (!CombatBehaviorContextAcquireObject_CheckObject(first) || !CombatBehaviorContextAcquireObject_CheckObject(second)) {
            CombatBehaviorContext_Fail();
        }
    }

    CombatAcquireObject first;
    CombatAcquireObject second;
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextAcquireObject* context = object.Get<CombatBehaviorContextAcquireObject>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1410d7ce0

// @f4 0x1410d7db0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Exit   combatbehaviortreenode.inl:297
namespace f4m_1410d7dc0 {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Exit
// Pops the caller's saved thread context off the behaviour thread's stack, exits the
// acquire context and releases the context frame it occupied.  // src: PDB 1.10.155

struct CombatBehaviorThread;

struct CombatBehaviorStack                     // src: PDB 1.10.155
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct CombatBehaviorObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;   // 0x00
    union
    {
        uint32_t uiStackIndex;           // 0x08
        uint64_t uiStackIndexAndPad;     // 0x08: popped and restored with its padding as one value
    };
};

struct BSTSmallArrayHeapAllocatorCore          // src: PDB 1.10.155
{
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BSTSmallArrayBuffer
    {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

struct CombatBehaviorStackFrame                // BSTTuple<CombatBehaviorTreeNode const *, unsigned int>  src: PDB 1.10.155
{
    const void* pNode;
    uint32_t uiOffset;
    uint32_t uiPad;
};

// BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *, unsigned int>, 16>  src: PDB 1.10.155
struct CombatBehaviorStackFrameArray
{
    BSTSmallArrayHeapAllocatorCore Allocator;                  // 0x000
    uint8_t InternalStorage[0x108 - sizeof(BSTSmallArrayHeapAllocatorCore)];
    uint32_t uiSize;                                           // 0x108
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
};

// CombatStaticBlackboardMemberArray<...>  src: PDB 1.10.155
struct CombatStaticBlackboardMemberArray
{
    BSTArrayHeapAllocator MemberArray;   // 0x00
    BSTArrayBase MemberArrayBase;        // 0x10
    uint32_t uiPad;                      // 0x14
    uint32_t uiMemberSize;               // 0x18
};

void CombatBehaviorContextAcquireObject_Exit(void* pContext);                  // CombatBehaviorContextAcquireObject::Exit
void CombatBehaviorContextAcquireObject_dtor(void* pContext);                  // CombatBehaviorContextAcquireObject::~CombatBehaviorContextAcquireObject
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance();  // CombatStaticBlackboardMemberArray<...>::QInstance

void CombatBehaviorTreeCreateContextNode_Exit(void* pNode, CombatBehaviorThread* apThread)
{
    uint8_t* pFrame = apThread->Stack.pBuffer + (apThread->Stack.uiSize - 16);
    CombatBehaviorThread* pSavedThread = *reinterpret_cast<CombatBehaviorThread**>(pFrame);
    uint64_t uiSavedStackIndex = *reinterpret_cast<uint64_t*>(pFrame + 8);
    apThread->Stack.uiSize -= 16;

    CombatBehaviorThread* pContextThread = apThread->ContextPtr.pThread;
    CombatBehaviorStackFrame* pFrames =
        pContextThread->StackFrameArray.Allocator.uiUsingInternalBuffer
            ? reinterpret_cast<CombatBehaviorStackFrame*>(&pContextThread->StackFrameArray.Allocator.Buffer)
            : reinterpret_cast<CombatBehaviorStackFrame*>(
                pContextThread->StackFrameArray.Allocator.Buffer.pExternal);

    CombatBehaviorContextAcquireObject_Exit(pContextThread->Stack.pBuffer + pFrames[apThread->ContextPtr.uiStackIndex].uiOffset);

    uint32_t uiMemberSize = (BSTSingletonImplicit_QInstance()->uiMemberSize + 3) & 0xFFFFFFFC;
    uint32_t uiFrameSize = uiMemberSize + 104;

    CombatBehaviorContextAcquireObject_dtor(apThread->Stack.pBuffer + (apThread->Stack.uiSize - uiFrameSize));

    uint32_t uiPaddedFrameSize = (uiFrameSize + 3) & 0xFFFFFFFC;
    uint32_t* pStackSize = &apThread->Stack.uiSize;

    *pStackSize -= uiPaddedFrameSize;
    apThread->ContextPtr.pThread = pSavedThread;
    apThread->ContextPtr.uiStackIndexAndPad = uiSavedStackIndex;
}
}   // namespace f4m_1410d7dc0

// @f4 0x1410d7e60
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410d7e70 {
extern void CombatBehaviorStack_Deallocate(void* value);

void CombatBehaviorTreeNodeObjectBase_Exit(void*, void* value)
{
    CombatBehaviorStack_Deallocate(value);
}
}   // namespace f4m_1410d7e70

// @f4 0x1410d7e70
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410d7e80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    uint8_t pad8[0x10];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};



void CombatBehaviorTreeNodeObjectBase_Exit_2(void* apArg1, Object* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)(apArg2->mc - 0x48)));
    if (sub->m18 != 0)
    {
        Object3* value2 = sub->m18;
        long count0 = _InterlockedDecrement((long*)&sub->m18->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->mc += -0x48;
}
}   // namespace f4m_1410d7e80

// @f4 0x1410d7ed0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410d7ee0 {
extern "C" void BSTArray_dtor_3(void* self);

struct Cls_1410d7ee0 {
    uint8_t unk00[0x18];
    void* ptr18;
};

struct RefObj_1410d7ee0 {
    void** vtable;
    volatile long refCount;
};

struct Buf_1410d7ee0 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_Exit_3(void* self, Buf_1410d7ee0* buf)
{
    Cls_1410d7ee0* obj = reinterpret_cast<Cls_1410d7ee0*>(buf->data + (buf->offset - 0x20));
    RefObj_1410d7ee0* p = static_cast<RefObj_1410d7ee0*>(obj->ptr18);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(void*)>(p->vtable[1])(p);
        }
    }
    BSTArray_dtor_3(obj);
    buf->offset -= 0x20;
}
}   // namespace f4m_1410d7ee0

// @f4 0x1410d7f20
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410d7f30 {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

void CombatBehaviorTreeNodeObjectBase_Exit_4(TargetObject* self, TargetObject* unk_arg1) {
    uint32_t size = unk_arg1->unk_field_2;
    void* base = unk_arg1->unk_field_0;
    
    size -= 8;
    void* target_ptr = (uint8_t*)base + size;
    
    CombatBehaviorFollowPath_dtor(target_ptr);
    
    unk_arg1->unk_field_2 -= 8;
}
}   // namespace f4m_1410d7f30

// @f4 0x1410d7f50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1410d7f60 {
// src: RTTI
class CombatBehaviorUseTurret;

template<typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

// Virtual slot 3: decrements the signed child counter at +0x0C of the given
// node by 8. Named after the identical twin bound at 0x14086fe70.
// src: reasoned name
template<typename T>
void CombatBehaviorTreeNodeObjectBase<T>::ShrinkChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -8;
}

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::ShrinkChildCount(void* node);
}   // namespace f4m_1410d7f60

// @f4 0x1410d7f60
// CombatBehaviorContext<CombatBehaviorContextAcquireObject>::Fail   combatbehaviorcontext.inl:35
namespace f4m_1410d7f70 {
struct ScrapStackEntry_1410d7f70
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410d7f70
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410d7f70* heap;
        ScrapStackEntry_1410d7f70 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410d7f70* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410d7f70& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_1410d7f70
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410d7f70 entries; // 010
};

__declspec(thread) extern ScrapStack_1410d7f70* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack_1410d7f70* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack_1410d7f70* stack);
void CombatBehaviorThread_Abort(ScrapStack_1410d7f70* stack);

void CombatBehaviorContext_Fail(void* address)
{
    ScrapStack_1410d7f70* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace f4m_1410d7f70

// @f4 0x1410d7fd0
// CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::FindMember   combatblackboard.inl:568
namespace f4m_1410d7fe0 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_1410d7fe0

// @f4 0x1410d80b0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::GetClassType   combatbehaviortreenode.h:231
namespace f4m_1410d80c0 {
extern int DAT_145ad8c08;
extern unsigned char DAT_145ad8c00[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetClassType()
{
    if ((DAT_145ad8c08 & 1) == 0)
    {
        DAT_145ad8c08 = DAT_145ad8c08 | 1;
        BSFixedString_ctor_2(DAT_145ad8c00, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8c00;
}
}   // namespace f4m_1410d80c0

// @f4 0x1410d8110
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::GetClassTyp   combatbehaviortreenode.h:231
namespace f4m_1410d8120 {
extern int DAT_145ad8bf8;
extern unsigned char DAT_145ad8bf0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_2()
{
    if ((DAT_145ad8bf8 & 1) == 0)
    {
        DAT_145ad8bf8 = DAT_145ad8bf8 | 1;
        BSFixedString_ctor_2(DAT_145ad8bf0, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8bf0;
}
}   // namespace f4m_1410d8120

// @f4 0x1410d8170
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410d8180 {
extern int DAT_145ad8bb0;
extern unsigned char DAT_145ad8ba8[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType()
{
    if ((DAT_145ad8bb0 & 1) == 0)
    {
        DAT_145ad8bb0 = DAT_145ad8bb0 | 1;
        BSFixedString_ctor_2(DAT_145ad8ba8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad8ba8;
}
}   // namespace f4m_1410d8180

// @f4 0x1410d81d0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410d81e0 {
extern int DAT_145ad8ba0;
extern unsigned char DAT_145ad8b98[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_2()
{
    if ((DAT_145ad8ba0 & 1) == 0)
    {
        DAT_145ad8ba0 = DAT_145ad8ba0 | 1;
        BSFixedString_ctor_2(DAT_145ad8b98, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8b98;
}
}   // namespace f4m_1410d81e0

// @f4 0x1410d8230
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410d8240 {
extern int DAT_145ad8b80;
extern unsigned char DAT_145ad8b78[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_3()
{
    if ((DAT_145ad8b80 & 1) == 0)
    {
        DAT_145ad8b80 = DAT_145ad8b80 | 1;
        BSFixedString_ctor_2(DAT_145ad8b78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8b78;
}
}   // namespace f4m_1410d8240

// @f4 0x1410d8290
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410d82a0 {
extern int DAT_145ad8b90;
extern unsigned char DAT_145ad8b88[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_4()
{
    if ((DAT_145ad8b90 & 1) == 0)
    {
        DAT_145ad8b90 = DAT_145ad8b90 | 1;
        BSFixedString_ctor_2(DAT_145ad8b88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8b88;
}
}   // namespace f4m_1410d82a0

// @f4 0x1410d82f0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::GetClassType   combatbehaviortreenode.h:92
namespace f4m_1410d8300 {
extern int DAT_145ad8bc0;
extern unsigned char DAT_145ad8bb8[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_5()
{
    if ((DAT_145ad8bc0 & 1) == 0)
    {
        DAT_145ad8bc0 = DAT_145ad8bc0 | 1;
        BSFixedString_ctor_2(DAT_145ad8bb8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8bb8;
}
}   // namespace f4m_1410d8300

// @f4 0x1410d8350
// CombatAcquireSearchDebugData::GetClassType   combatbehavioracquire.h:224
namespace f4m_1410d8360 {
extern uint32_t DAT_145ad8b74, DAT_145ad8b70;
extern const char DAT_142d66938[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetClassType() {
    if (!(DAT_145ad8b74 & 1)) {
        DAT_145ad8b74 |= 1;
        return DAT_145ad8b70 = CombatObjectBase_GenerateClassType(DAT_142d66938);
    }
    return DAT_145ad8b70;
}
}   // namespace f4m_1410d8360

// @f4 0x1410d83e0
// CombatBehaviorContextChild<CombatBehaviorContextAcquireObject,CombatBehaviorAction>::GetContext   combatbehaviorcontext.inl:16
namespace f4m_1410d83f0 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1410d83f0()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_1410d83f0

// @f4 0x1410d8430
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::GetFirst   bstarray.inl:519
namespace f4m_1410d8440 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1410d8440

// @f4 0x1410d8440
// BSTArray<InteractionUtils::MarkerData,BSScrapArrayAllocator>::GetFirst   bstarray.inl:519
namespace f4m_1410d8450 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1410d8450

// @f4 0x1410d8450
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::GetFirst   bstarray.inl:519
namespace f4m_1410d8460 {
__int64 BSTArray_GetFirst_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1410d8460

// @f4 0x1410d8460
// BGSLoadedReferenceCollection::GetFurnitureMap   bgsloadedreferencecollection.h:125
namespace f4m_1410d8470 {
// BGSLoadedReferenceCollection_GetFurnitureMap: returns address 0x188 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BGSLoadedReferenceCollection_GetFurnitureMap(void* self) { return (char*)self + 0x188; }
}   // namespace f4m_1410d8470

// @f4 0x1410d8470
// CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase>::GetMemberSize   combatblackboard.inl:733
namespace f4m_1410d8480 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance();

int CombatBehaviorStaticBlackboardBase_GetMemberSize()
{
    Object* obj = BSTSingletonImplicit_QInstance();
    return obj->field;
}
}   // namespace f4m_1410d8480

// @f4 0x1410d8490
// CombatBehaviorContext<CombatBehaviorContextAcquireObject>::GetObjectExtraSize   combatbehaviorcontext.inl:67
namespace f4m_1410d84a0 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1410d84a0

// @f4 0x1410d84c0
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_1410d84d0 {
extern int DAT_145ad8c08;
extern unsigned char DAT_145ad8c00[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type();

void* CombatBehaviorTreeConditionalNode_GetType()
{
    if ((DAT_145ad8c08 & 1) == 0)
    {
        DAT_145ad8c08 = DAT_145ad8c08 | 1;
        BSFixedString_ctor_2(DAT_145ad8c00, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type);
    }
    return DAT_145ad8c00;
}
}   // namespace f4m_1410d84d0

// @f4 0x1410d8520
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::GetType   combatbehaviortreenode.h:230
namespace f4m_1410d8530 {
extern int DAT_145ad8bf8;
extern unsigned char DAT_145ad8bf0[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_2();

void* CombatBehaviorTreeConditionalNode_GetType_2()
{
    if ((DAT_145ad8bf8 & 1) == 0)
    {
        DAT_145ad8bf8 = DAT_145ad8bf8 | 1;
        BSFixedString_ctor_2(DAT_145ad8bf0, "CombatBehaviorTreeConditionalNode");
        atexit_f(GetClassType_2_destroy_type_2);
    }
    return DAT_145ad8bf0;
}
}   // namespace f4m_1410d8530

// @f4 0x1410d8580
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410d8590 {
extern int DAT_145ad8bb0;
extern unsigned char DAT_145ad8ba8[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_3();

void* CombatBehaviorTreeNodeObjectBase_GetType()
{
    if ((DAT_145ad8bb0 & 1) == 0)
    {
        DAT_145ad8bb0 = DAT_145ad8bb0 | 1;
        BSFixedString_ctor_2(DAT_145ad8ba8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_3);
    }
    return DAT_145ad8ba8;
}
}   // namespace f4m_1410d8590

// @f4 0x1410d85e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410d85f0 {
extern int DAT_145ad8ba0;
extern unsigned char DAT_145ad8b98[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_4();

void* CombatBehaviorTreeNodeObjectBase_GetType_2()
{
    if ((DAT_145ad8ba0 & 1) == 0)
    {
        DAT_145ad8ba0 = DAT_145ad8ba0 | 1;
        BSFixedString_ctor_2(DAT_145ad8b98, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_4);
    }
    return DAT_145ad8b98;
}
}   // namespace f4m_1410d85f0

// @f4 0x1410d8640
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410d8650 {
extern int DAT_145ad8b80;
extern unsigned char DAT_145ad8b78[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_5();

void* CombatBehaviorTreeNodeObjectBase_GetType_3()
{
    if ((DAT_145ad8b80 & 1) == 0)
    {
        DAT_145ad8b80 = DAT_145ad8b80 | 1;
        BSFixedString_ctor_2(DAT_145ad8b78, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_5);
    }
    return DAT_145ad8b78;
}
}   // namespace f4m_1410d8650

// @f4 0x1410d86a0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410d86b0 {
extern int DAT_145ad8b90;
extern unsigned char DAT_145ad8b88[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_6();

void* CombatBehaviorTreeNodeObjectBase_GetType_4()
{
    if ((DAT_145ad8b90 & 1) == 0)
    {
        DAT_145ad8b90 = DAT_145ad8b90 | 1;
        BSFixedString_ctor_2(DAT_145ad8b88, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_6);
    }
    return DAT_145ad8b88;
}
}   // namespace f4m_1410d86b0

// @f4 0x1410d8700
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::GetType   combatbehaviortreenode.h:91
namespace f4m_1410d8710 {
extern int DAT_145ad8bc0;
extern unsigned char DAT_145ad8bb8[];
void BSFixedString_ctor_2(void*, const char*);
void atexit_f(void (*)());
void GetClassType_2_destroy_type_7();

void* CombatBehaviorTreeNodeObjectBase_GetType_5()
{
    if ((DAT_145ad8bc0 & 1) == 0)
    {
        DAT_145ad8bc0 = DAT_145ad8bc0 | 1;
        BSFixedString_ctor_2(DAT_145ad8bb8, "CombatBehaviorTreeNodeObject");
        atexit_f(GetClassType_2_destroy_type_7);
    }
    return DAT_145ad8bb8;
}
}   // namespace f4m_1410d8710

// @f4 0x1410d8760
// CombatBehaviorTreeValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquire   combatbehaviortreenode.h:283
namespace f4m_1410d8770 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
struct OpEquals {};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410d8770
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals > > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*Value.Expression.Operand1.Function)() == Value.Expression.Operand2;
}
}   // namespace f4m_1410d8770

// @f4 0x1410d87d0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1410d87e0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1410d87e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1410d87e0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1410d87e0

// @f4 0x1410d8810
// CombatBehaviorContextAcquireObject::IsFurniture   combatbehavioracquire.h:79
namespace f4m_1410d8820 {
class CombatBehaviorContextAcquireObject
{
public:
    bool CombatBehaviorContextAcquireObject_IsFurniture() const;

    uint64_t unk00;
    TESForm* object;        // 0x08
};

// Condition of the combat behavior tree: the object to acquire has the form type 0x2a or 0x37.
bool CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject_IsFurniture() const
{
    if (object)
    {
        const int formType = object->cFormType;
        if (formType == 0x2a || formType == 0x37)
            return true;
    }
    return false;
}
}   // namespace f4m_1410d8820

// @f4 0x1410d8a80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410d8a90 {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned __int64 u18;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorFindObject_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x20;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	}
	CombatBehaviorFindObject_LoadGame((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace f4m_1410d8a90

// @f4 0x1410d8af0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410d8b00 {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFollowPath_ctor(void* ptr);
extern "C" void CombatBehaviorFollowPath_LoadGame(void* ptr, void* src);

struct Cls_1410d8b00 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_2(Cls_1410d8b00* self, Cls_1410d8b00* other, void* src)
{
    uint32_t newOffset = other->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    void* dst = other->data + oldOffset;
    if (dst != nullptr) {
        CombatBehaviorFollowPath_ctor(dst);
    }
    void* dst2 = other->data + other->offset120;
    CombatBehaviorFollowPath_LoadGame(dst2, src);
}
}   // namespace f4m_1410d8b00

// @f4 0x1410d8b50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1410d8b60 {
// The byte buffer grown by this node's slot-7 handler: a data pointer, a
// capacity and a byte count, plus an offset used by the child update.
struct TurretNodeBuffer {
    char* data;
    uint32_t capacity;
    uint32_t size;
    char reserved[0x110];
    uint32_t childOffset;
};

void CombatBehaviorStack_CheckBuffer(TurretNodeBuffer* buffer, uint32_t count);
void AITimer_LoadGame(void* target, void* source);

void CombatBehaviorTreeNodeObjectBase_LoadGame_3(void* /*self*/, TurretNodeBuffer* buffer, void* source)
{
    uint32_t oldSize = buffer->size;
    uint32_t newSize = oldSize + 8;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t prevSize = buffer->size;
    buffer->size = newSize;

    int* entry = reinterpret_cast<int*>(buffer->data + prevSize);
    if (entry) {
        entry[0] = static_cast<int>(0xff7fffff);
        entry[1] = static_cast<int>(0xff7fffff);
    }

    void* child = buffer->data + buffer->childOffset;
    AITimer_LoadGame(child, source);
}
}   // namespace f4m_1410d8b60

// @f4 0x1410d8bb0
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_1410d8bc0 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_3(void*);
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
        BSFixedString_ctor_3(&local);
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
}   // namespace f4m_1410d8bc0

// @f4 0x1410d8cf0
// CombatBehaviorContextAcquireObject::QHasSecondaryObject   combatbehavioracquire.h:80
namespace f4m_1410d8d00 {
struct Record_1410d8d00 { unsigned char unknown[0x48]; float value; };

bool CombatBehaviorContextAcquireObject_QHasSecondaryObject(const Record_1410d8d00* self)
{
    return !(self->value < 0.0f);
}
}   // namespace f4m_1410d8d00

// @f4 0x1410d8d00
// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> > >::QInstance   bstsingleton.h:412
namespace f4m_1410d8d10 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());
void QInstance_10_destroy_instance();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_1410d8d10 {
    SingletonArray_1410d8d10() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad8bc4;
extern uint32_t DAT_145ad8be8;
extern SingletonArray_1410d8d10 DAT_145ad8bc8;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_1410d8d10* GetSingletonArray_1410d8d10()
{
    long state = DAT_145ad8bc4;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad8bc4, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad8bc4;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad8be8 & 1)) {
        DAT_145ad8be8 |= 1;
        DAT_145ad8bc8.SingletonArray_1410d8d10::SingletonArray_1410d8d10();
        atexit_f(QInstance_10_destroy_instance);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad8bc4 = 2;
    }
    return &DAT_145ad8bc8;
}
}   // namespace f4m_1410d8d10

// @f4 0x1410d8e00
// CombatBehaviorContextAcquireObject::QObject   combatbehavioracquire.h:75
namespace f4m_1410d8e10 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* CombatBehaviorContextAcquireObject_QObject(void* value)
{
    return value;
}
}   // namespace f4m_1410d8e10

// @f4 0x1410d8e50
// CombatBehaviorContextAcquireObject::QSecondaryObject   combatbehavioracquire.h:76
namespace f4m_1410d8e60 {
// Same code as 0x1425d6290 (matched). Original name unknown.

void* CombatBehaviorContextAcquireObject_QSecondaryObject(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}
}   // namespace f4m_1410d8e60

// @f4 0x1410d8e60
// CombatBehaviorContextAcquireObject::RetrievePath   combatbehavioracquire.h:89
namespace f4m_1410d8e70 {
struct RefCounted_1410d8e70 {
    void* vtable;
    long refCount;
};

struct Holder_1410d8e70 {
    uint64_t unk00[12];
    RefCounted_1410d8e70* ptr;
};

extern "C" RefCounted_1410d8e70** CombatBehaviorContextAcquireObject_RetrievePath(Holder_1410d8e70* self, RefCounted_1410d8e70** out)
{
    RefCounted_1410d8e70* p = self->ptr;
    *out = p;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    RefCounted_1410d8e70* old = self->ptr;
    *out = p;
    if (old != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(old->vtable);
            reinterpret_cast<void(*)(RefCounted_1410d8e70*)>(vtbl[1])(old);
        }
    }
    return out;
}
}   // namespace f4m_1410d8e70

// @f4 0x1410d8ec0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_1410d8ed0 {
extern "C" void CombatStaticBlackboard_SaveGame(void* self, void* arg);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

struct Cls_1410d8ed0 {
    uint8_t* ptr00;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame(void* self, Cls_1410d8ed0* arg2, void* arg3)
{
    uint8_t* base = arg2->ptr00 + arg2->offset120;
    CombatStaticBlackboard_SaveGame(base, arg3);
    CombatAcquireObject_SaveGame(base, arg3);
    CombatAcquireObject_SaveGame(base + 0x30, arg3);
    void* v = *reinterpret_cast<void**>(base + 0x60);
    CombatObjectT_Save(arg3, v);
}
}   // namespace f4m_1410d8ed0

// @f4 0x1410d8f10
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410d8f20 {
uint64_t CombatObjectT_Save(uint64_t, uint64_t);
uint64_t CombatAcquireObject_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    CombatObjectT_Save(arg3, value3);
    return CombatAcquireObject_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x10, arg3);
}
}   // namespace f4m_1410d8f20

// @f4 0x1410d8f50
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410d8f60 {
// Combat object save: writes the packed object state into a save buffer.
extern "C" void CombatObjectT_Save(void* apSaveBuffer, unsigned __int64 aObject);
// CombatAcquireObject::SaveGame  // src: PDB 1.10.155
extern "C" void CombatAcquireObject_SaveGame(void* apObject, void* apSaveBuffer);
// AITimer::SaveGame  // src: PDB 1.10.155
extern "C" void AITimer_SaveGame(void* apTimer, void* apSaveBuffer);

// Combat behavior thread: script stack used by the behavior tree nodes.
struct CombatBehaviorThread
{
    unsigned char* pBuffer;         // 0x00
    char pad[0x120 - sizeof(void*)];
    unsigned int uiStackPosition;   // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::SaveGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_SaveGame_2(void*, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    unsigned char* pNodeData = &apThread->pBuffer[apThread->uiStackPosition];

    CombatObjectT_Save(apSaveGameBuffer, *(unsigned __int64*)pNodeData);
    CombatAcquireObject_SaveGame(pNodeData + 8, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x40, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x38, apSaveGameBuffer);
}
}   // namespace f4m_1410d8f60

// @f4 0x1410d8fa0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410d8fb0 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorFindObject_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorFindObject_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1410d8fb0

// @f4 0x1410d8fc0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410d8fd0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_4(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFollowPath_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410d8fd0

// @f4 0x1410d8fe0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1410d8ff0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_5(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace f4m_1410d8ff0

// @f4 0x1410d9000
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> >::SaveGame   combatblackboard.inl:623
namespace f4m_1410d9010 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_1410d9010

// @f4 0x1410d90c0
// CombatBehaviorContextAcquireObject::SetObject   combatbehavioracquire.h:82
namespace f4m_1410d90d0 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void BGSObjectInstance_op_assign(void*, void*);

void CombatBehaviorContextAcquireObject_SetObject(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	BGSObjectInstance_op_assign(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	unsigned int v0 = apArg1->u28;
	apThis->u28 = v0;
}
}   // namespace f4m_1410d90d0

// @f4 0x1410d9120
// CombatBehaviorContextAcquireObject::SetSecondaryObject   combatbehavioracquire.h:83
namespace f4m_1410d9130 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member38_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
};

void BGSObjectInstance_op_assign(void*, void*);

void CombatBehaviorContextAcquireObject_SetSecondaryObject(Object* apThis, Arg1* apArg1)
{
	apThis->u30 = apArg1->u0;
	BGSObjectInstance_op_assign(&apThis->k38, &apArg1->k8);
	apThis->u48 = apArg1->u18;
	apThis->u4c = apArg1->u1c;
	apThis->u50 = apArg1->u20;
	apThis->u54 = apArg1->u24;
	unsigned int v0 = apArg1->u28;
	apThis->u58 = v0;
}
}   // namespace f4m_1410d9130

// @f4 0x1410d93e0
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1410d93f0 {
struct Entry_1410d93f0 {
    uint8_t unk00[0x68];
};

struct EntryArray_1410d93f0 {
    Entry_1410d93f0* data;
};

void BSTArrayInternal_SwapElements(void* dest, void* src, void* temp, uint32_t itemSize);

void BSTArray_Swap(EntryArray_1410d93f0* array, uint32_t index, uint32_t otherIndex)
{
    Entry_1410d93f0 temp;
    Entry_1410d93f0* data = array->data;
    BSTArrayInternal_SwapElements(&data[index], &data[otherIndex], &temp, sizeof(Entry_1410d93f0));
}
}   // namespace f4m_1410d93f0

// @f4 0x1410d9420
// BSTArrayInternal::SwapItems<CombatBehaviorFindObject::ObjectData,104>::Swap   bstarray.inl:1231
namespace f4m_1410d9430 {
void BSTArrayInternal_SwapElements(void* a, void* b, void* buffer, uint32_t size);

void BSTArrayInternal_SwapItems_Swap(void* a, void* b)
{
    uint8_t buffer[0x68];
    BSTArrayInternal_SwapElements(a, b, buffer, sizeof(buffer));
}
}   // namespace f4m_1410d9430

// @f4 0x1410d9440
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410d9450 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9450 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireFurniture_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9450 {
    void CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410d9450* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9450::CombatBehaviorTreeNodeObjectBase_Update(BehaviorThread1410d9450* thread)
{
    CombatBehaviorAcquireFurniture_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9450

// @f4 0x1410d9450
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410d9460 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9460 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAcquireItem_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9460 {
    void CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410d9460* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9460::CombatBehaviorTreeNodeObjectBase_Update_2(BehaviorThread1410d9460* thread)
{
    CombatBehaviorAcquireItem_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9460

// @f4 0x1410d9460
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410d9470 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9470 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9470 {
    void CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410d9470* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9470::CombatBehaviorTreeNodeObjectBase_Update_3(BehaviorThread1410d9470* thread)
{
    CombatBehaviorFindObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9470

// @f4 0x1410d9470
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410d9480 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9480 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFollowPath_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9480 {
    void CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410d9480* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9480::CombatBehaviorTreeNodeObjectBase_Update_4(BehaviorThread1410d9480* thread)
{
    CombatBehaviorFollowPath_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9480

// @f4 0x1410d9480
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Update   combatbehaviortreenode.inl:38
namespace f4m_1410d9490 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9490 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorUseTurret_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9490 {
    void CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410d9490* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9490::CombatBehaviorTreeNodeObjectBase_Update_5(BehaviorThread1410d9490* thread)
{
    CombatBehaviorUseTurret_Update(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9490

// @f4 0x1410d9490
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::UpdateContext   combatbehaviortreenode.inl:271
namespace f4m_1410d94a0 {
struct Object_1410d94a0;

struct Object_1410d94a0
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
unsigned char CombatBehaviorContextAcquireObject_CheckObject(void*, void*);
void CombatBehaviorContext_Fail(void*);

void CombatBehaviorTreeCreateContextNode_UpdateContext(void* apArg1, void* apArg2, Object_1410d94a0* apArg3)
{
    void* value = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = apArg2;
    if ((CombatBehaviorContextAcquireObject_CheckObject(apArg3, apArg3)) == 0 || (CombatBehaviorContextAcquireObject_CheckObject(apArg3, &apArg3->m30)) == 0)
    {
        CombatBehaviorContext_Fail(apArg3);
    }
    CombatBehaviorController_pCurrentThread = value;
}
}   // namespace f4m_1410d94a0

// @f4 0x1410d9500
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_1410d9510 {
// CombatBehaviorTreeConditionalNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410d9510

// @f4 0x1410d9510
// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::Validate   combatbehaviortreenode.inl:231
namespace f4m_1410d9520 {
// CombatBehaviorTreeConditionalNode_Validate_2: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_2(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410d9520

// @f4 0x1410d9520
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::Validate   combatbehaviortreenode.inl:319
namespace f4m_1410d9530 {
// CombatBehaviorTreeCreateContextNode_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410d9530

// @f4 0x1410d9530
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410d9540 {
class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410d9540

// @f4 0x1410d9540
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410d9550 {
class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_2(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410d9550

// @f4 0x1410d9550
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410d9560 {
class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410d9560

// @f4 0x1410d9560
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410d9570 {
class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_4(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410d9570

// @f4 0x1410d9570
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::Validate   combatbehaviortreenode.h:89
namespace f4m_1410d9580 {
class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_5(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace f4m_1410d9580

// @f4 0x142abc540
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142abc550 {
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
}   // namespace f4m_142abc550

// @f4 0x142abc570
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142abc580 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142abc580

// @f4 0x142abc580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142abc590 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142abc590

// @f4 0x142abc590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142abc5a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142abc5a0

// @f4 0x142abc5a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142abc5b0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abc5b0

// @f4 0x142abc5b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abc5c0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abc5c0

// @f4 0x142abc5c0
// `dynamic initializer for 'AcquireObjectTimerKey''   combatbehavioracquire.cpp:82
namespace f4m_142abc5d0 {
extern char DAT_142d66958;

struct KeyObject {
    void* vtable;
};

extern KeyObject AcquireObjectTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_AcquireObjectTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_AcquireObjectTimerKey() {
    CombatBlackboardMemberBase_ctor(&AcquireObjectTimerKey_f, &DAT_142d66958);
    AcquireObjectTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &AcquireObjectTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_AcquireObjectTimerKey);
}
}   // namespace f4m_142abc5d0

// @f4 0x142abc640
// `dynamic initializer for 'AcquireObjectTree''   combatbehavioracquire.cpp:138
namespace f4m_142abc650 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAcquireObject {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAcquireObject AcquireObjectTree_f;
// vtable of CombatBehaviorTreeAcquireObject (src: RTTI)
extern const void* const DAT_142d66978[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_AcquireObjectTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "AcquireObject": dynamic initializer of the global CombatBehaviorTreeAcquireObject
void InitCombatBehaviorTreeAcquireObject()
{
    CombatBehaviorTree_ctor(&AcquireObjectTree_f, "AcquireObject");
    AcquireObjectTree_f.vtable = DAT_142d66978;
    atexit_f(destroy_AcquireObjectTree);
}
}   // namespace f4m_142abc650

// @f4 0x142abc680
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abc690 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abc690

// @f4 0x142abc6a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abc6b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abc6b0

// @f4 0x142abc6c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142abc6d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142abc6d0

// @f4 0x142abc6d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abc6e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abc6e0

// @f4 0x142abc6f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142abc700 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142abc700

// @f4 0x142abc710
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142abc720 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142abc720

// @f4 0x142abc730
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142abc740 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142abc740

// @f4 0x142abc750
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142abc760 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142abc760

// @f4 0x142abc770
// `dynamic initializer for 'registerCombatAcquireSearchDebugData''   combatbehavioracquire.cpp:1221
namespace f4m_142abc780 {
struct GlobalObject;
extern GlobalObject registerCombatAcquireSearchDebugData_f;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatAcquireSearchDebugData();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAcquireSearchDebugData()
{
    AutoRegisterCombatObject_ctor(&registerCombatAcquireSearchDebugData_f);
    return atexit_f(destroy_registerCombatAcquireSearchDebugData);
}
}   // namespace f4m_142abc780

// @f4 0x142abc790
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abc7a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad8b64;
extern float DAT_145ad8b68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad8b64 = fBS2HkScaleSC_f;
	DAT_145ad8b68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abc7a0

// @f4 0x142abc7c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abc7d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad8b54;
extern float DAT_145ad8b58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad8b54 = fHk2BSScaleSC;
	DAT_145ad8b58 = fHk2BSScaleSC;
}
}   // namespace f4m_142abc7d0

// @f4 0x142beb780
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142beb790 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142beb790() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142beb790

// @f4 0x142beb7e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142beb7f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142beb7f0

// @f4 0x142beb7f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142beb800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142beb800

// @f4 0x142beb800
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142beb810 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142beb810

// @f4 0x142beb810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142beb820

// @f4 0x142beb820
// `dynamic atexit destructor for 'AcquireObjectTimerKey''
namespace f4m_142beb830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AcquireObjectTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_AcquireObjectTimerKey() { CombatBlackboardMemberBase_dtor(&AcquireObjectTimerKey_f); }
}   // namespace f4m_142beb830

// @f4 0x142beb830
// `dynamic atexit destructor for 'AcquireObjectTree''
namespace f4m_142beb840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AcquireObjectTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_AcquireObjectTree_2() { CombatBehaviorTree_dtor(&AcquireObjectTree_f); }
}   // namespace f4m_142beb840

// @f4 0x142beb840
// `BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject,CombatBehaviorContextBase> > >::QInstance'::`10'::`dynamic atexit destruct
namespace f4m_142beb850 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray DAT_145ad8bc8;
void BSTArray_DestructItems_4(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void QInstance_10_destroy_instance()
{
    if (DAT_145ad8bc8.heap.data) {
        BSTArray_DestructItems_4(&DAT_145ad8bc8, 0, DAT_145ad8bc8.base.size);
        DAT_145ad8bc8.heap.Deallocate();
        DAT_145ad8bc8.base.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145ad8bc8.base);
    BSTArrayHeapAllocator_dtor(&DAT_145ad8bc8.heap);
}
}   // namespace f4m_142beb850

// @f4 0x142beb8a0
// `dynamic atexit destructor for 'registerCombatAcquireSearchDebugData''
namespace f4m_142beb8b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* registerCombatAcquireSearchDebugData_f;

void destroy_registerCombatAcquireSearchDebugData()
{
    registerCombatAcquireSearchDebugData_f = &DAT_142d096b8;
}
}   // namespace f4m_142beb8b0

// @f4 0x142beb8b0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<AIProcess,bool (__cdecl AIProcess::*)(void)const> > >::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8c00;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type() { BSFixedString_dtor(&DAT_145ad8c00); }
}   // namespace f4m_142beb8c0

// @f4 0x142beb8c0
// `CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >::GetClassTy
namespace f4m_142beb8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8bf0;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_2() { BSFixedString_dtor(&DAT_145ad8bf0); }
}   // namespace f4m_142beb8d0

// @f4 0x142beb8d0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8ba8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_3() { BSFixedString_dtor(&DAT_145ad8ba8); }
}   // namespace f4m_142beb8e0

// @f4 0x142beb8e0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b98;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_4() { BSFixedString_dtor(&DAT_145ad8b98); }
}   // namespace f4m_142beb8f0

// @f4 0x142beb8f0
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b78;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_5() { BSFixedString_dtor(&DAT_145ad8b78); }
}   // namespace f4m_142beb900

// @f4 0x142beb900
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8b88;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_6() { BSFixedString_dtor(&DAT_145ad8b88); }
}   // namespace f4m_142beb910

// @f4 0x142beb910
// `CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>::GetClassType'::`2'::`dynamic atexit destructor for 'type''
namespace f4m_142beb920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad8bb8;
void BSFixedString_dtor(void *object);

void GetClassType_2_destroy_type_7() { BSFixedString_dtor(&DAT_145ad8bb8); }
}   // namespace f4m_142beb920
