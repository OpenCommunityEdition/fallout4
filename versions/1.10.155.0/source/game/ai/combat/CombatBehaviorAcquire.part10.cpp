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

// @f4 0x1410d77b0
// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1410d77c0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1410d77c0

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

// @f4 0x142beb810
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142beb820 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142beb820
