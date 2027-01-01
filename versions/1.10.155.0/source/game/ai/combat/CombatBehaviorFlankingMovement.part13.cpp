#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <atomic>
#include "MemoryManager.h"
#include <cstdint>
#include "BSPathingLocation.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x1411177b0
// CombatBehaviorContextFlankingMovement::SaveGame   combatbehaviorflankingmovement.cpp:196
namespace f4m_1411177c0 {
struct CombatTargetLocation; // src: PDB 1.10.155

// src: PDB 1.10.155
struct CombatBehaviorContextFlankingMovement
{
    CombatTargetLocation* spTargetLocation; // NiPointer

    void SaveGame(void* apSaveGameBuffer);
};

extern void CombatStaticBlackboard_SaveGame(CombatBehaviorContextFlankingMovement* apThis, void* apSaveGameBuffer);
extern void CombatObjectT_Save(void* apSaveGameBuffer, unsigned __int64 auiTarget);

// src: PDB 1.10.155
void CombatBehaviorContextFlankingMovement::SaveGame(void* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame(this, apSaveGameBuffer);
    CombatObjectT_Save(apSaveGameBuffer, (unsigned __int64)this->spTargetLocation);
}
}   // namespace f4m_1411177c0

// @f4 0x1411177e0
// CombatBehaviorContextFlankingMovement::LoadGame   combatbehaviorflankingmovement.cpp:205
namespace f4m_1411177f0 {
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

class LoadedObject;

void CombatStaticBlackboard_LoadGame(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through CombatStaticBlackboard_LoadGame, then the object pointer at +0 from the source.
class LoadedObject
{
public:
	void CombatBehaviorContextFlankingMovement_LoadGame(LoadSource* a_source);

	NiPointer<NiRefObject> m_object;  // 00
};

void LoadedObject::CombatBehaviorContextFlankingMovement_LoadGame(LoadSource* a_source)
{
	CombatStaticBlackboard_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
}
}   // namespace f4m_1411177f0

// @f4 0x141118130
// CombatBehaviorFlank::SaveGame   combatbehaviorflankingmovement.cpp:853
namespace f4m_141118140 {
extern "C" void CombatObjectT_Save(void* self, void* value);

struct FUN_141118140_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void CombatBehaviorFlank_SaveGame(FUN_141118140_Struct* self, void* out)
{
    CombatObjectT_Save(out, self->unk00);
    CombatObjectT_Save(out, self->unk08);
    CombatObjectT_Save(out, self->unk10);
    CombatObjectT_Save(out, self->unk18);
}
}   // namespace f4m_141118140

// @f4 0x141118180
// CombatBehaviorFlank::LoadGame   combatbehaviorflankingmovement.cpp:865
namespace f4m_141118190 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class RefObj_141118190 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load
extern RefObj_141118190* CombatObjectT_Load(void* apLoadGameBuffer) throw();

// src: PC_PDB_2019 0x141118190
class CombatBehaviorFlank {
public:
    RefObj_141118190* spPath;                       // 0x00
    RefObj_141118190* spAimController;              // 0x08
    RefObj_141118190* spTargetLocationSearch;       // 0x10
    RefObj_141118190* spTargetLocationSearchResult; // 0x18
    void LoadGame(void* apLoadGameBuffer);
};

void CombatBehaviorFlank::LoadGame(void* apLoadGameBuffer)
{
    RefObj_141118190* n = CombatObjectT_Load(apLoadGameBuffer);
    RefObj_141118190* old = spPath;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spPath = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load(apLoadGameBuffer);
    old = spAimController;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spAimController = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load(apLoadGameBuffer);
    old = spTargetLocationSearch;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spTargetLocationSearch = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load(apLoadGameBuffer);
    old = spTargetLocationSearchResult;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spTargetLocationSearchResult = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
}
}   // namespace f4m_141118190

// @f4 0x141118ac0
// CombatBehaviorChase::SaveGame   combatbehaviorflankingmovement.cpp:947
namespace f4m_141118ad0 {
// The receiver of the collected values.  src: reasoned name
struct Collector;

// A node with four collected pointers.  src: reasoned name
struct CollectSource {
    void* first;   // +0x00
    void* second;  // +0x08
    void* third;   // +0x10
    void* fourth;  // +0x18
};

// Forwards one value to the collector.  src: reasoned name
extern "C" void CombatObjectT_Save(Collector* collector, void* value);

// Collects the node's four values in the engine's order.  src: reasoned name
void CollectValues(CollectSource* self, Collector* collector)
{
    CombatObjectT_Save(collector, self->first);
    CombatObjectT_Save(collector, self->fourth);
    CombatObjectT_Save(collector, self->second);
    CombatObjectT_Save(collector, self->third);
}
}   // namespace f4m_141118ad0

// @f4 0x141118b10
// CombatBehaviorChase::LoadGame   combatbehaviorflankingmovement.cpp:959
namespace f4m_141118b20 {
extern "C" void* CombatObjectT_Load(void* self);

struct Cls_141118b20 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct RefCounted_141118b20 {
    uint8_t unk00[8];
    volatile long refCount;
};

static inline void Assign_141118b20(void** slot, void* value)
{
    void* old = *slot;
    if (old != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_141118b20*>(value)->refCount);
        }
        *slot = value;
        if (old != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_141118b20*>(old)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
}

extern "C" void CombatBehaviorChase_LoadGame(Cls_141118b20* self, void* arg)
{
    void* r = CombatObjectT_Load(arg);
    Assign_141118b20(&self->unk00, r);

    r = CombatObjectT_Load(arg);
    Assign_141118b20(&self->unk18, r);

    r = CombatObjectT_Load(arg);
    Assign_141118b20(&self->unk08, r);

    r = CombatObjectT_Load(arg);
    Assign_141118b20(&self->unk10, r);
}
}   // namespace f4m_141118b20

// @f4 0x1411191b0
// CombatBehaviorStalk::SaveGame   combatbehaviorflankingmovement.cpp:1046
namespace f4m_1411191c0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned __int64 u10;
};

void AITimer_SaveGame(void*);
void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatBehaviorStalk_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	AITimer_SaveGame(&apThis->k8);
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatObjectT_Save(auiArg1, apThis->u10);
}
}   // namespace f4m_1411191c0

// @f4 0x1411191f0
// CombatBehaviorStalk::LoadGame   combatbehaviorflankingmovement.cpp:1057
namespace f4m_141119200 {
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
    NiPointer() : m_pObject(0) {}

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

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public CombatObject {
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorContextFlankingMovement)
class CombatBehaviorContextFlankingMovement;

// The action base of a behavior with a flanking-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Stalks the target.  src: PC_PDB_2019 CombatBehaviorStalk
class CombatBehaviorStalk : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    AITimer StalkTimer;
    NiPointer<CombatTrackTargetAimController> spAimController;
};

// Reads the stalk timer, the path and the aim controller from a save game.  src: PC_PDB_2019 0x141119200
void CombatBehaviorStalk::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    StalkTimer.LoadGame(apLoadGameBuffer);
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatTrackTargetAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_141119200

// @f4 0x141119680
// CombatBehaviorFlankDistant::Update   combatbehaviorflankingmovement.cpp:1178
namespace f4m_141119690 {
struct ScrapStack;

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack* stack);

class UnknownObject_141119690
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t type;   // 14
    bool IsRanged() const { return type >= 1 && type <= 4; }
};

struct UnknownHolder_141119690
{
    UnknownObject_141119690* object;   // 00
};

bool CombatBehavior_CheckTargetChanged(UnknownHolder_141119690* holder);

void CombatBehaviorFlankDistant_Update(UnknownHolder_141119690* holder)
{
    holder->object->Unk05();
    if (holder->object->type == 6)
    {
        ScrapStack* stack = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else if (!holder->object->IsRanged() || CombatBehavior_CheckTargetChanged(holder))
    {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_141119690

// @f4 0x141119720
// CombatBehaviorFlankDistant::SaveGame   combatbehaviorflankingmovement.cpp:1190
namespace f4m_141119730 {
extern "C" void CombatObjectT_Save(void* self, void* value);

extern "C" void CombatBehaviorFlankDistant_SaveGame(void* self, void* out)
{
    void* first = *reinterpret_cast<void**>(self);
    CombatObjectT_Save(out, first);
    void* second = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    CombatObjectT_Save(out, second);
}
}   // namespace f4m_141119730

// @f4 0x141119760
// CombatBehaviorFlankDistant::LoadGame   combatbehaviorflankingmovement.cpp:1200
namespace f4m_141119770 {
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

void CombatBehaviorFlankDistant_LoadGame(RefHolder* holder, void* source)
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
}   // namespace f4m_141119770

// @f4 0x141119d20
// CombatBehaviorDistract::Update   combatbehaviorflankingmovement.cpp:1441
namespace f4m_141119d30 {
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The object CombatPath virtual slot 17 returns (the CombatPathT overrides return their pointer at +0x80).
class CombatPathRequestData {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    uint32_t uiUnknown30;
    uint32_t uiUnknown34;
    uint16_t usUnknown38;
    uint8_t ucUnknown3A;
    uint8_t ucFlags;            // +0x3b
    uint32_t uiUnknown3C;
    float fUnknown40;           // +0x40
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class NiPoint3;

class CombatPath : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void VirtualSlot08();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void VirtualSlot16();
    virtual CombatPathRequestData* VirtualSlot17();

    bool IsStateActive() const { return uiState >= 1 && uiState <= 4; }

    void Restart();

    uint32_t uiUnknown10;
    uint32_t uiState;           // +0x14
};

class CombatDisableAimController : public NiRefObject {
};

class CombatFlankingSearchData : public NiRefObject {
public:
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    uint32_t uiSide;            // +0x58, toggled between 0 and 1
};

class CombatBehaviorThread {
public:
    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimer {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fStartTime; }
    bool IsExpired() const { return GetElapsedTime() >= fDuration; }
    void Start(float afDuration) {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }

    float fStartTime;
    float fDuration;
};

namespace BSRandom {
    float Float0To1();
}

extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime;
extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax;
extern SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance;
extern SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance;

class CombatBehavior {
protected:
    bool CheckTargetChanged();
};

class CombatBehaviorAction : public CombatBehavior {
};

class CombatBehaviorContextFlankingMovement {
public:
    bool CheckShouldDistract() const;
};

template <class Context, class Base>
class CombatBehaviorContextChild : public Base {
public:
    Context* GetContext() const;
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction> {
};

class CombatBehaviorDistract : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement> {
public:
    void Update();

    NiPointer<CombatPath> spPath;                             // +0x00
    NiPointer<CombatDisableAimController> spAimController;    // +0x08
    NiPointer<CombatFlankingSearchData> spSearchData;         // +0x10
    AITimer UpdateTimer;                                      // +0x18
};

// src: PC_PDB_2019 0x141119d30
void CombatBehaviorDistract::Update()
{
    spPath->Update();
    if (!spPath->IsStateActive() || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }
    float fpathDistance = 0.0f;
    if (spPath->uiState == 2) {
        if (UpdateTimer.GetElapsedTime() >= fCombatFlankingDistractUpdateTimeMax.uValue.f
            || (UpdateTimer.IsExpired() && spPath->GetPathDistance(fpathDistance) && !(fpathDistance >= fCombatFlankingDistractUpdateDistance.uValue.f))) {
            if (!GetContext()->CheckShouldDistract()) {
                CombatBehaviorController_pCurrentThread->Ascend();
                return;
            }
            spPath->Restart();
            UpdateTimer.Start(fCombatFlankingDistractUpdateTime.uValue.f);
            const float fChance = fCombatFlankingDistractSwitchDirectionChance.uValue.f;
            if (!(BSRandom::Float0To1() > fChance)) {
                spSearchData->uiSide = !spSearchData->uiSide;
                CombatPathRequestData* pRequest = spPath->VirtualSlot17();
                pRequest->ucFlags &= ~3;
                pRequest->fUnknown40 = FLT_MAX;
            }
        }
    }
}
}   // namespace f4m_141119d30

// @f4 0x141119e60
// CombatBehaviorDistract::SaveGame   combatbehaviorflankingmovement.cpp:1474
namespace f4m_141119e70 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatBehaviorDistract_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_Save(auiArg1, apThis->u0);
	CombatObjectT_Save(auiArg1, apThis->u8);
	CombatObjectT_Save(auiArg1, apThis->u10);
	AITimer_SaveGame(&apThis->k18, auiArg1);
}
}   // namespace f4m_141119e70

// @f4 0x141119eb0
// CombatBehaviorDistract::LoadGame   combatbehaviorflankingmovement.cpp:1487
namespace f4m_141119ec0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObj_141119ec0 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

extern RefObj_141119ec0* CombatObjectT_Load(void* src) throw();
extern void AITimer_LoadGame(void* dst, void* src) throw();

struct Holder_141119ec0 {
    RefObj_141119ec0* a;
    RefObj_141119ec0* b;
    RefObj_141119ec0* c;
    char rest[1];
    void CombatBehaviorDistract_LoadGame(void* src, void* extra);
};

void Holder_141119ec0::CombatBehaviorDistract_LoadGame(void* src, void* extra)
{
    RefObj_141119ec0* n = CombatObjectT_Load(src);
    RefObj_141119ec0* old = a;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        a = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load(src);
    old = b;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        b = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = CombatObjectT_Load(src);
    old = c;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        c = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    AITimer_LoadGame(rest, src);
}
}   // namespace f4m_141119ec0

// @f4 0x14111a100
// CombatBehaviorTreeFlankingMovement::Initialize   combatbehaviorflankingmovement.cpp:90
namespace f4m_14111a110 {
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



struct WatchNode : TreeNode { float duration; };
struct FlankingContext;
struct ConditionalNode : TreeNode { bool (*test)(const FlankingContext*); bool inverted; };
bool CombatBehaviorContextFlankingMovement_CheckShouldDistract(const FlankingContext*);
bool CombatBehaviorContextFlankingMovement_CheckShouldStalk(const FlankingContext*);
extern const char DAT_142d6d988;
extern const char DAT_142d6d8c8;
extern const char DAT_142d6d808;
extern const char DAT_142d6d748;
extern const char DAT_142d0acd8;
extern const char DAT_142d6d688;
extern const char DAT_142d6d9e8;
extern const char DAT_142d6d5c8;
extern const char DAT_142d0ad98;
extern const char DAT_142d0ac18;
extern const char DAT_142d6d508;

void CombatBehaviorTreeFlankingMovement_Initialize(BehaviorTree* tree)
{
    WatchNode* watch;
    if (WatchNode* storage = AllocateNode<WatchNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d988;
        storage->duration = 1.0f;
        watch = storage;
    } else {
        watch = 0;
    }
    TreeNode* distant;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d8c8;
        distant = storage;
    } else {
        distant = 0;
    }
    TreeNode* chase;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d808;
        chase = storage;
    } else {
        chase = 0;
    }
    TreeNode* flank;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d748;
        flank = storage;
    } else {
        flank = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0acd8;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* distract;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d688;
        distract = storage;
    } else {
        distract = 0;
    }
    ConditionalNode* distractCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d9e8;
        storage->test = CombatBehaviorContextFlankingMovement_CheckShouldDistract;
        storage->inverted = false;
        distractCondition = storage;
    } else {
        distractCondition = 0;
    }
    char distractConditionLabel[260];
    FormatTextBuffer(distractConditionLabel, sizeof(distractConditionLabel), "ConditionalNode - %s", "Distract");
    FixedString distractConditionText;
    BSFixedString_op_assign(&distractCondition->name, BSFixedString_ctor(&distractConditionText, distractConditionLabel));
    BSFixedString_dtor(&distractConditionText);
    CombatBehaviorTreeNode_AddChild(distractCondition, distract);
    TreeBranch distractBranch;
    CombatBehaviorTree_AddNode(&distractBranch, "Distract", distract);
    TreeNode* stalk;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d5c8;
        stalk = storage;
    } else {
        stalk = 0;
    }
    ConditionalNode* stalkCondition;
    if (ConditionalNode* storage = AllocateNode<ConditionalNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d9e8;
        storage->test = CombatBehaviorContextFlankingMovement_CheckShouldStalk;
        storage->inverted = false;
        stalkCondition = storage;
    } else {
        stalkCondition = 0;
    }
    char stalkConditionLabel[260];
    FormatTextBuffer(stalkConditionLabel, sizeof(stalkConditionLabel), "ConditionalNode - %s", "Stalk");
    FixedString stalkConditionText;
    BSFixedString_op_assign(&stalkCondition->name, BSFixedString_ctor(&stalkConditionText, stalkConditionLabel));
    BSFixedString_dtor(&stalkConditionText);
    CombatBehaviorTreeNode_AddChild(stalkCondition, stalk);
    TreeBranch stalkBranch;
    CombatBehaviorTree_AddNode(&stalkBranch, "Stalk", stalk);
    TreeNode* sequence;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ad98;
        sequence = storage;
    } else {
        sequence = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d0ac18;
        repeat = storage;
    } else {
        repeat = 0;
    }
    TreeNode* context;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &DAT_142d6d508;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch watchBranch;
    TreeBranch* watchBranchResult = CombatBehaviorTree_AddNode(&watchBranch, "Watch Target", watch);
    TreeBranch distantBranch;
    TreeBranch* distantBranchResult = CombatBehaviorTree_AddNode(&distantBranch, "Flank Distant", distant);
    TreeBranch chaseBranch;
    TreeBranch* chaseBranchResult = CombatBehaviorTree_AddNode(&chaseBranch, "Chase", chase);
    TreeBranch flankBranch;
    TreeBranch* flankBranchResult = CombatBehaviorTree_AddNode(&flankBranch, "Flank", flank);
    TreeBranch* flankBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(flankBranchResult, chaseBranchResult);
    flankBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(flankBranchChildren, distantBranchResult);
    flankBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(flankBranchChildren, watchBranchResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorBranchResult = CombatBehaviorTree_AddNode(&selectorBranch, "Flank Selector", selector);
    TreeBranch* selectorBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(selectorBranchResult, flankBranchChildren);
    TreeBranch* stalkBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(&stalkBranch, &distractBranch);
    stalkBranchChildren = CombatBehaviorTree_TreeBuilder_op_convert(stalkBranchChildren, selectorBranchChildren);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceBranchResult = CombatBehaviorTree_AddNode(&sequenceBranch, "Flank Sequence", sequence);
    TreeBranch* sequenceBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(sequenceBranchResult, stalkBranchChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchResult = CombatBehaviorTree_AddNode(&repeatBranch, "Flank Repeat", repeat);
    TreeBranch* repeatBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(repeatBranchResult, sequenceBranchChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchResult = CombatBehaviorTree_AddNode(&contextBranch, "Flanking Movement Context", context);
    TreeBranch* contextBranchChildren = CombatBehaviorTree_TreeBuilder_op_at(contextBranchResult, repeatBranchChildren);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(contextBranchChildren);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    sequenceBranch.Release();
    stalkBranch.Release();
    distractBranch.Release();
    selectorBranch.Release();
    flankBranch.Release();
    chaseBranch.Release();
    distantBranch.Release();
    watchBranch.Release();
}
}   // namespace f4m_14111a110

// @f4 0x14111a8e0
// CombatFlankingSearchData::CombatFlankingSearchData   combatbehaviorflankingmovement.cpp:267
namespace f4m_14111a8f0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}

    float x, y, z;
};

extern long NiRefObject_ms_uiObjects;          // live NiRefObject count
extern NiPoint3 NiPoint3_ZERO;      // NiPoint3 zero

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    CombatObjectBase() {}
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    CombatObjectT() {}
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    CombatObject() {}
};

class CombatFlankingSearchData : public CombatObject {
public:
    CombatFlankingSearchData(float afFlankDistance, float afRange);
    virtual void* DeleteThis(uint32_t flags);

    NiPoint3 StartLocation;     // 0x10
    NiPoint3 GoalLocation;      // 0x1c
    NiPoint3 StartDirection;    // 0x28
    NiPoint3 ChosenLocation;    // 0x34
    float fStartAngle;          // 0x40
    float fGoalAngle;           // 0x44
    float fCurrentAngle;        // 0x48
    float fStartDistance;       // 0x4c
    float fFlankDistance;       // 0x50
    float fRange;               // 0x54
    uint32_t uiDirection;       // 0x58
};

// src: PC_PDB_2019 0x14111a8f0
CombatFlankingSearchData::CombatFlankingSearchData(float afFlankDistance, float afRange)
    : StartLocation(NiPoint3_ZERO),
      GoalLocation(NiPoint3_ZERO),
      StartDirection(NiPoint3_ZERO),
      ChosenLocation(NiPoint3_ZERO),
      fStartAngle(0.0f),
      fGoalAngle(0.0f),
      fCurrentAngle(0.0f),
      fStartDistance(0.0f),
      fFlankDistance(afFlankDistance),
      fRange(afRange),
      uiDirection(0)
{
}
}   // namespace f4m_14111a8f0

// @f4 0x14111aad0
// CombatFlankingSearchData::SaveGame   combatbehaviorflankingmovement.cpp:292
namespace f4m_14111aae0 {
struct SaveBuffer;
void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer* buffer, uint32_t requiredSize);

struct SearchPoint {
    float x, y, z;
    SearchPoint& operator=(const SearchPoint& source) {
        x = source.x;
        y = source.y;
        z = source.z;
        return *this;
    }

};

struct SaveBuffer {
    void* unknown00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    template<class T>
    void Write(T value) {
        const uint32_t end = size + sizeof(value);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T*>(data + size) = value;
        size = end;
    }
};

struct CombatFlankingSearchData {
    uint8_t unknown00[0x10];
    SearchPoint points[4];
    float values[6];
    uint32_t state;

    void Save(SaveBuffer& buffer) const;
};

// src: RTTI identifies the owner. The routine serializes four points, six floats and a state word.
void CombatFlankingSearchData::Save(SaveBuffer& buffer) const {
    buffer.Write(points[0]);
    buffer.Write(points[1]);
    buffer.Write(points[2]);
    buffer.Write(points[3]);
    buffer.Write(values[0]);
    buffer.Write(values[1]);
    buffer.Write(values[2]);
    buffer.Write(values[3]);
    buffer.Write(values[4]);
    buffer.Write(values[5]);
    buffer.Write(state);
}
}   // namespace f4m_14111aae0

// @f4 0x14111ad10
// CombatFlankingSearchData::LoadGame   combatbehaviorflankingmovement.cpp:309
namespace f4m_14111ad20 {
struct LoadSource;

void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// Four points and seven floats, read from the source one after another (each point as three 4-byte elements).
struct PointSetRecord
{
	void*    unk00;      // 00
	void*    unk08;      // 08
	NiPoint3 m_point10;  // 10
	NiPoint3 m_point1C;  // 1C
	NiPoint3 m_point28;  // 28
	NiPoint3 m_point34;  // 34
	float    m_value40;  // 40
	float    m_value44;  // 44
	float    m_value48;  // 48
	float    m_value4C;  // 4C
	float    m_value50;  // 50
	float    m_value54;  // 54
	float    m_value58;  // 58

	void CombatFlankingSearchData_LoadGame(LoadSource* a_source);
};

void PointSetRecord::CombatFlankingSearchData_LoadGame(LoadSource* a_source)
{
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point10, 12, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point1C, 12, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point28, 12, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_point34, 12, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value40, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value44, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value48, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value4C, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value50, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value54, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value58, 4, 4);
}
}   // namespace f4m_14111ad20

// @f4 0x14111ae80
// CombatPathingGoalPolicyFlank::SaveGame   combatbehaviorflankingmovement.cpp:384
namespace f4m_14111ae90 {
extern "C" {
    void CombatPathingGoalPolicyFindTargetLocation_SaveGame(void* param);
    void CombatObjectT_Save(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00[6];
    void* field_0x30;
};

void CombatPathingGoalPolicyFlank_SaveGame(TargetObject* self, void* param_rdx) {
    void* param_rdi = param_rdx;
    TargetObject* param_rbx = self;

    CombatPathingGoalPolicyFindTargetLocation_SaveGame(self);

    void* arg_rdx = param_rbx->field_0x30;
    CombatObjectT_Save(param_rdi, arg_rdx);
}
}   // namespace f4m_14111ae90

// @f4 0x14111aec0
// CombatPathingGoalPolicyFlank::LoadGame   combatbehaviorflankingmovement.cpp:393
namespace f4m_14111aed0 {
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

class LoadedObject;

void CombatPathingGoalPolicyFindTargetLocation_LoadGame(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through CombatPathingGoalPolicyFindTargetLocation_LoadGame, then the object pointer at +0x30 from the source.
class LoadedObject
{
public:
	void CombatPathingGoalPolicyFlank_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
};

void LoadedObject::CombatPathingGoalPolicyFlank_LoadGame(LoadSource* a_source)
{
	CombatPathingGoalPolicyFindTargetLocation_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
}
}   // namespace f4m_14111aed0

// @f4 0x14111af20
// CombatPathingSearchPolicyFlank::GetNodeKey   combatbehaviorflankingmovement.cpp:433
namespace f4m_14111af30 {
struct Inner_14111af30
{
    char pad000[0x30];
    void* ptr30;            // 0x30
    uint16_t id38;          // 0x38
    char pad03a[0x48 - 0x3a];
    uint32_t flags48;       // 0x48
    char pad04c[0x50 - 0x4c];
    void* ptr50;            // 0x50
};

struct Holder_14111af30
{
    char pad000[0x58];
    uint32_t fallback58;    // 0x58
};

struct Owner_14111af30
{
    char pad000[0x118];
    Inner_14111af30* inner; // 0x118
};

struct Context_14111af30
{
    Owner_14111af30* owner;     // 0x00
    char pad008[0x10];
    Holder_14111af30* holder;   // 0x18
};

struct Position_14111af30
{
    char pad000[0x10];
    float x;                // 0x10
    float y;                // 0x14
};

uint32_t CombatPathingSearchPolicyFlank_GetNodeKey(Context_14111af30* context, const Position_14111af30* pos)
{
    Inner_14111af30* inner = context->owner->inner;
    uint32_t low;
    if (inner)
    {
        if (inner->ptr50 && !inner->ptr30 && inner->id38 == 0xffff)
            low = 0xf;
        else
            low = inner->flags48 & 0xf;
    }
    else
        low = context->holder->fallback58;
    int y = (int)pos->y;
    int x = (int)pos->x;
    return ((uint32_t)(x << 18) & 0xfffc0000) | (((uint32_t)y & 0x3fff) << 4) | low;
}
}   // namespace f4m_14111af30

// @f4 0x14111c180
// CombatPathingSearchPolicyFlank::CalculateCost   combatbehaviorflankingmovement.cpp:670
namespace f4m_14111c190 {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

class CombatNavmeshSearchNode {
public:
    const NiPoint3& GetPosition() const { return location.point; }

private:
    BSFastNavmeshTriLocation location;
    float cost;
    unsigned short index;
    unsigned char edge;
    unsigned char flags;
};

template <class Node, class Edge> class AStarNode {
public:
    uint64_t GetKey() const { return key; }

private:
    float cost;
    float heuristic;
    Node node;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** previous;
    AStarNode* next;
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;

class CombatNavmeshSearch {
public:
    const CombatAStarNode* GetFallbackNode() const { return fallbackNode; }

private:
    unsigned char searchState[0x118];
    const CombatAStarNode* fallbackNode;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }
};

template <class Key, class Value> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value> class BSTHashMap {
    typedef BSTScatterTableEntry<Key, Value> Entry;

public:
    bool Get(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = Find(key, hash);
        const bool found = entry != nullptr;
        if (found && &entry->value != &value)
            value = entry->value;
        return found;
    }

private:
    const Entry* Find(const Key& key, unsigned int hash) const
    {
        const Entry* found = nullptr;
        const Entry* table = entries;
        if (table) {
            const Entry* entry = &table[hash & (size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    unsigned int tableFlags;
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    unsigned int allocatorState;
    Entry* entries;
};

class CombatPathingRequest;
class CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& source, const CombatNavmeshSearchNode& destination,
                        const BSFastNavmeshEdgeHandle& edge, float distance) const;

protected:
    CombatNavmeshSearch* search;
    CombatPathingRequest* request;
    uint8_t traversalFlags[8];
};

class CombatFlankingSearchData;
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    float CalculateCost(const CombatNavmeshSearchNode& source, const CombatNavmeshSearchNode& destination,
                        const BSFastNavmeshEdgeHandle& edge, float distance);

private:
    CombatFlankingSearchData* flankingData;
    unsigned char flankingState[0x10];
    BSTHashMap<unsigned int, BSTTuple<unsigned char, bool>> visitedLocations;
};

extern "C" const float DAT_14371f4a8;
extern "C" const float DAT_14371f4c0;
extern "C" const float DAT_14371f4d8;
extern "C" const float DAT_142c48d60;

struct FlankGridKey {
    unsigned int tier : 4;
    unsigned int y : 14;
    unsigned int x : 14;

    unsigned int GetWord() const
    {
        unsigned int word;
        static_assert(sizeof(word) == sizeof(FlankGridKey), "flank grid key is one word");
        memcpy(&word, this, sizeof(word));
        return word;
    }
};

// src: PC_PDB_2019 0x14111c190
float CombatPathingSearchPolicyFlank::CalculateCost(const CombatNavmeshSearchNode& source,
                                                   const CombatNavmeshSearchNode& destination,
                                                   const BSFastNavmeshEdgeHandle& edge, float distance)
{
    float cost = CombatPathingSearchPolicyStandard::CalculateCost(source, destination, edge, distance);
    const unsigned int tier = static_cast<unsigned int>(search->GetFallbackNode()->GetKey()) & 0xf;
    const unsigned int scaledTier = tier / 2;
    if (scaledTier != 0)
        cost *= ((scaledTier + 1) / 2) * DAT_14371f4a8;

    const float inverseGridSize = DAT_142c48d60 / DAT_14371f4d8;
    const NiPoint3& position = destination.GetPosition();
    const unsigned int x = static_cast<int>(inverseGridSize * position.x);
    const unsigned int y = static_cast<int>(inverseGridSize * position.y);
    const FlankGridKey gridKey = {tier, y, x};
    const unsigned int key = gridKey.GetWord();
    BSTTuple<unsigned char, bool> visits;
    if (visitedLocations.Get(key, visits) && visits.first != 0)
        cost *= ((visits.first + 1) / 2) * DAT_14371f4c0;
    return cost;
}
}   // namespace f4m_14111c190

// @f4 0x14111c760
// CombatPathingSearchPolicyFlank::SaveGame   combatbehaviorflankingmovement.cpp:777
namespace f4m_14111c770 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void CombatPathingSearchPolicyStandard_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatPathingSearchPolicyFlank_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingSearchPolicyStandard_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u20);
	CombatObjectT_Save(auiArg1, apThis->u18);
}
}   // namespace f4m_14111c770

// @f4 0x14111c7a0
// CombatPathingSearchPolicyFlank::LoadGame   combatbehaviorflankingmovement.cpp:787
namespace f4m_14111c7b0 {
class RefObject {
public:
    virtual void Unknown();
    virtual void Destroy();
    void DecRefCount()
    {
        uint32_t count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }

    long refCount;
};

struct RefPointer {
    RefObject* object;
    RefPointer& operator=(RefObject* value)
    {
        RefObject* previous = object;
        if (previous != value) {
            if (value) {
                _InterlockedIncrement(&value->refCount);
            }
            object = value;
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }
};

struct ObjectHolder {
    void* vtable;
    uint64_t field08;
    uint64_t field10;
    RefPointer first;
    RefPointer second;
    void CombatPathingSearchPolicyFlank_LoadGame(void* source);
};

void CombatPathingSearchPolicyStandard_LoadGame(ObjectHolder* holder, void* source);
RefObject* CombatObjectT_Load(void* source);

void ObjectHolder::CombatPathingSearchPolicyFlank_LoadGame(void* source)
{
    CombatPathingSearchPolicyStandard_LoadGame(this, source);
    second = CombatObjectT_Load(source);
    first = CombatObjectT_Load(source);
}
}   // namespace f4m_14111c7b0

// @f4 0x14111c830
// CombatPathingSearchPolicyFlank::operator=   combatbehaviorflankingmovement.cpp:766
namespace f4m_14111c840 {
// src: PC_PDB_2019 0x14111c840 (declaration types; members are read and written at byte offsets)

void BSTHashMapBase_CopyTo(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyFlank_op_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(self) = *(uint64_t*)(a1);
    *(uint64_t*)(self + 0x8) = *(uint64_t*)(a1 + 0x8);
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint64_t*)(self + 0x20);
    t1 = *(uint64_t*)(a1 + 0x20);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x20) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x18);
    t4 = *(uint64_t*)(a1 + 0x18);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x18) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    BSTHashMapBase_CopyTo((a1 + 0x28), (self + 0x28));
}
}   // namespace f4m_14111c840

// @f4 0x14111c980
// CombatPathingGoalPolicyFlankDistant::SaveGame   combatbehaviorflankingmovement.cpp:1138
namespace f4m_14111c990 {
// CombatPathingGoalPolicyFlankDistant_SaveGame: writes a record into a save buffer: the three floats at +0x8, the three at +0x14 and the float at
// +0x20. Each value is copied first, the buffer grows (BGSSaveGameBuffer_ExpandBuffer) when the write would pass its capacity, then the
// value is stored at the write position, which moves past it. The record, the buffer and the vector are private
// stand-ins in own words.

// A point of three floats that copies its components one by one, as the engine's 3-float point does in the New Vegas
// decompilation (member-wise copy constructor) and the Skyrim SE decompilation (member-wise assignment).
struct Vector3
{
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
    Vector3& operator=(const Vector3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class SaveBuffer
{
public:
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);   // grows the data to hold at least size bytes

    template <class T>
    void Write(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

    uint8_t unknown000[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

class Record
{
public:
    void CombatPathingGoalPolicyFlankDistant_SaveGame(SaveBuffer* buffer) const;

    uint8_t unknown000[0x8];
    Vector3 unknown008;
    Vector3 unknown014;
    float unknown020;
};

void Record::CombatPathingGoalPolicyFlankDistant_SaveGame(SaveBuffer* buffer) const
{
    buffer->Write(unknown008);
    buffer->Write(unknown014);
    buffer->Write(unknown020);
}
}   // namespace f4m_14111c990

// @f4 0x14111ca70
// CombatPathingGoalPolicyFlankDistant::LoadGame   combatbehaviorflankingmovement.cpp:1147
namespace f4m_14111ca80 {
struct RecordWriter;
struct Point3
{
    float x;
    float y;
    float z;
};

void BGSLoadGameBuffer_LoadDataEndian(RecordWriter* writer, const void* value, uint32_t bytes, uint32_t elementSize);

struct SegmentRecord
{
    void* dispatch;
    Point3 start;
    Point3 end;
    float radius;

    void CombatPathingGoalPolicyFlankDistant_LoadGame(RecordWriter* writer) const;
};

void SegmentRecord::CombatPathingGoalPolicyFlankDistant_LoadGame(RecordWriter* writer) const
{
    BGSLoadGameBuffer_LoadDataEndian(writer, &start, sizeof(start), sizeof(start.x));
    BGSLoadGameBuffer_LoadDataEndian(writer, &end, sizeof(end), sizeof(end.x));
    BGSLoadGameBuffer_LoadDataEndian(writer, &radius, sizeof(radius), sizeof(radius));
}
}   // namespace f4m_14111ca80

// @f4 0x14111cb00
// CombatPathingGoalPolicyDistract::LoadGame   combatbehaviorflankingmovement.cpp:1267
namespace f4m_14111cb10 {
extern "C" void* CombatObjectT_Load(void* self);

struct RefCounted_14111cb10 {
    void* vtable;
    long refCount;
};

struct Object_14111cb10 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RefCounted_14111cb10* unk28;
};

extern "C" void CombatPathingGoalPolicyDistract_LoadGame(Object_14111cb10* self, void* arg)
{
    RefCounted_14111cb10* newPtr = static_cast<RefCounted_14111cb10*>(CombatObjectT_Load(arg));
    RefCounted_14111cb10* oldPtr = self->unk28;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->unk28 = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                typedef void (*ReleaseFunc)(RefCounted_14111cb10*);
                ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[1]);
                release(oldPtr);
            }
        }
    }
}
}   // namespace f4m_14111cb10

// @f4 0x14111d490
// <lambda_046cf4b8d48cea5112bb0ba0d08b3ace>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14111d4a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_046cf4b8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14111d4a0

// @f4 0x14111d5a0
// <lambda_8786da4666d2cce7fc6c368ed03a3a5a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14111d5b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8786da46_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14111d5b0

// @f4 0x14111d5c0
// <lambda_8786da4666d2cce7fc6c368ed03a3a5a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14111d5d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_8786da46(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14111d5d0

// @f4 0x14111d6d0
// <lambda_600aafb83368a0bdf5bae2906e982b0d>::operator()   combatsharedpath.inl:260
namespace f4m_14111d6e0 {
struct Object_14111d6e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14111d6e0 handleRef;
};

struct PathSource_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14111d6e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14111d6e0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14111d6e0 {
    Params_14111d6e0* params;
};

struct __declspec(align(16)) ReferenceHolder_14111d6e0 {
    Reference_14111d6e0* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, Reference_14111d6e0** reference);
float CombatUtilities_CalculateDistanceSquared(Reference_14111d6e0* reference, const void* points);

static inline const void* PointsOrNull_14111d6e0(const PathSource_14111d6e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14111d6e0(const Filter_14111d6e0* self, Reference_14111d6e0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared(reference, PointsOrNull_14111d6e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14111d6e0
int lambda_600aafb8_op_call(Filter_14111d6e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14111d6e0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, &sppartner.pointer);

    Reference_14111d6e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14111d6e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14111d6e0

// @f4 0x14111d7a0
// <lambda_5e0c38323293c18675ab2fb38a7abd9e>::operator()   combatsharedpath.inl:260
namespace f4m_14111d7b0 {
struct Reference_14111d6e0;
struct Reference_140853bf0;

struct Object_14111d7b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14111d7b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14111d7b0 handleRef;
};

struct PathSource_14111d7b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14111d7b0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14111d7b0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14111d7b0 {
    Params_14111d7b0* params;
};

struct __declspec(align(16)) ReferenceHolder_14111d7b0 {
    Reference_14111d7b0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_14111d6e0**);
float CombatUtilities_CalculateDistanceSquared(Reference_14111d6e0*,const void*);

static inline const void* PointsOrNull_14111d7b0(const PathSource_14111d7b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14111d7b0(const Filter_14111d7b0* self, Reference_14111d7b0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_14111d6e0*)((Reference_140853bf0*)reference), PointsOrNull_14111d7b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14111d7b0
int lambda_5e0c3832_op_call(Filter_14111d7b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14111d7b0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_14111d6e0**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_14111d7b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14111d7b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14111d7b0

// @f4 0x14111de90
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_5e0c38323293c18675ab2fb38a7abd9e> >   bstarray.h:614
namespace f4m_14111dea0 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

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
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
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
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_14111dea0

// @f4 0x14111e0a0
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_600aafb83368a0bdf5bae2906e982b0d> >   bstarray.h:614
namespace f4m_14111e0b0 {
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
}   // namespace f4m_14111e0b0

// @f4 0x14111f540
// Find<BSFastNavmeshEdgeHandle,<lambda_ee5bc0ed227472b6e00ebfca5c6f694d>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14111f550 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14111f550(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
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
}   // namespace f4m_14111f550

// @f4 0x1411206e0
// AutoRegisterCombatObject<CombatFlankingSearchData>::AutoRegisterCombatObject<CombatFlankingSearchData>   combatobject.h:106
namespace f4m_1411206f0 {
// AutoRegisterCombatObject<CombatFlankingSearchData>: registers a combat object
// type with the combat object factory. The registration object becomes the
// creator of its own type, keyed by the type's class type.  src: PDB 1.10.155

extern const char DAT_142d6b9e0[];    // "CombatFlankingSearch"
extern const unsigned char DAT_142d6ba20[];  // vtable of the registration base class  src: PDB 1.10.155
extern const unsigned char DAT_142d6ba60[];  // vtable of the registered creator  src: PDB 1.10.155
extern unsigned int DAT_145ad9360;    // cached class type of CombatFlankingSearch  src: PDB 1.10.155
extern unsigned int DAT_145ad9364;    // guard of the cached class type  src: PDB 1.10.155

unsigned int CombatObjectBase_GenerateClassType(const char* name);  // CombatObjectBase::GenerateClassType
void* BSTSingletonImplicit_QInstance_2();                         // BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance
void BSCRC32_GenerateCRC_2(unsigned int* crc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC

// One entry of the factory's scatter table: key, creator, chain link.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager: capacity, free count and the entry block.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager; its scatter table sits behind the manager's header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that keeps the value an overwritten bucket held.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool BSTScatterTableKernel_SetAt(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void BSTScatterTableBase_Rehash(FactoryScatterTable* table);                   // Rehash

void* AutoRegisterCombatObject_ctor_13(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    // Class types are generated once and cached.
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        classType = CombatObjectBase_GenerateClassType(DAT_142d6b9e0);
        DAT_145ad9360 = classType;
    }
    else
    {
        classType = DAT_145ad9360;
    }

    key = classType;
    value = self;
    *(void**)self = (void*)DAT_142d6ba20;

    manager = (FactoryManager*)BSTSingletonImplicit_QInstance_2();
    table = &manager->factories;
    BSCRC32_GenerateCRC_2(&crc, classType, 0);
    hash = crc;

    entries = table->entries;
    // Insert the pair, growing the table until a free bucket takes it.
    while (!BSTScatterTableKernel_SetAt(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        BSTScatterTableBase_Rehash(table);
        entries = table->entries;
    }

    *(void**)self = (void*)DAT_142d6ba60;
    return self;
}
}   // namespace f4m_1411206f0

// @f4 0x141121e20
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolic   combatpathbuilder.inl:203
namespace f4m_141121e30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

extern "C" uint8_t DAT_14374dd40[];
extern "C" unsigned char DAT_142d6dda8[];
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);
void* CombatPathingSearchPolicyTunnel_Setup(Object2*, void*);

struct Object2
{
    void* __restrict m0;
    void* m8;
    int m10;
    uint8_t m14;
    uint8_t pad15[0x3];
    void* m18;
    void* m20;
    bool pad28[0xc];
    uint32_t m3c;
    void* m34;
    void* __restrict m40;
    char pad48[0x8];
    void* m50;
    int32_t m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf6();
    virtual void vf3();
    virtual void vf5();
    virtual void vf7();
    virtual bool vf8(void*);
};

struct Object4
{
    bool pad0[0x170];
    Object3* m170;
};

struct Object
{
    void* vftable;
    char pad8[0x168];
    Object3* m170;
    bool pad178[0x50];
    int m1c8;
    int8_t pad1cc[0x4];
    Object4* m1d0;
    uint8_t pad1d8[0x20u];
    void* m1f8;
    Object2 m200;
};

void* CombatNavmeshSearchT_ctor(Object* __restrict apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    Object2* sub;
    apArg1->m1f8 = 0;
    sub = &apArg1->m200;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 65536;
    (&sub->m14)[0] = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    *(uint64_t*)((uint8_t*)sub + 0x34) = 0;
    *(uint32_t*)((uint8_t*)sub + 0x3c) = 0;
    sub->m50 = 0;
    (&sub->m40)[0] = DAT_14374dd40;
    sub->m58 = 0;
    sub->m5c = 0;
    apArg1->vftable = DAT_142d6dda8;
    if (!((apArg1->m170)->vf8(apArg1)))
    {
        apArg1->m1c8 = 2;
    }
    (&apArg1->m1d0)[0] = (Object4*)(apArg1);
    auto t1 = apArg1->m170;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1d0, ((((t1)))));
    CombatPathingSearchPolicyTunnel_Setup(sub, apArg1);
    return apArg1;
}
}   // namespace f4m_141121e30

// @f4 0x141121ef0
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>   combatpathbuilder.inl:203
namespace f4m_141121f00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x168];
    Object3* __restrict m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4];
    void* m1d0;
    uint8_t pad1d8[0x20];
    void* m1f8;
    unsigned char m200;
};

struct Object2
{
    Object4* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    Object7* m18;
    void* m20;
    int8_t pad28[0xc];
    int m3c;
    void* __restrict m34;
    void* __restrict m40;
    uint8_t pad48[0x8];
    void* m50;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    uint8_t pad0[0x168];
    Object6* __restrict m168;
    Object5* m170;
};

struct Object5
{
    uint8_t pad0[0x58];
    unsigned char m58;
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object7
{
    uint8_t pad0[0x44];
    float m44;
};

extern float DAT_14371f6a0;
extern unsigned char DAT_142d6dd48[];
extern unsigned char DAT_14374dd40[];
void* CombatFlankingSearchData_Setup(void*, void*, void*);
void* CombatPathingSearchPolicyFlank_Setup(Object2*, void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);

void* CombatNavmeshSearchT_ctor_2(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1f8 = 0;
    Object2* sub = (Object2*)&apArg1->m200;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0x10000;
    (&sub->m14)[0] = 0;
    sub->m18 = 0;
    sub->m20 = 0;
    *(uint64_t*)((uint8_t*)sub + 0x34) = 0;
    *(uint32_t*)((uint8_t*)sub + 0x3c) = 0;
    sub->m40 = DAT_14374dd40;
    sub->m50 = 0;
    apArg1->m0 = DAT_142d6dd48;
    unsigned char result2 = ((apArg1->m170))->vf8(apArg1);
    if (result2 == 0)
    {
        (&apArg1->m1c8)[0] = 2;
    }
    apArg1->m1d0 = apArg1;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1d0, (&apArg1->m170)[0]);
    CombatPathingSearchPolicyFlank_Setup(sub, apArg1);
    {
      auto t1 = sub->m18;
      CombatFlankingSearchData_Setup(t1, &sub->m0->m168->m18, &sub->m0->m170->m58);
    }
    CombatPathingSearchPolicyFlank_Setup(sub, apArg1);
    (&sub->m18->m44)[0] = DAT_14371f6a0;
    return apArg1;
}
}   // namespace f4m_141121f00

// @f4 0x141122190
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSea   combatpathbuilder.inl:203
namespace f4m_1411221a0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <typename T, typename Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSPathingSolution {
    uint8_t pad0[0xad];
    bool fieldAD;
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual bool Validate(CombatNavmeshSearch* search);

    uint8_t pad8[0x08];
    NiPoint3 pos1;
    uint8_t pad1C[0x3c];
    NiPoint3 pos2;
};

class CombatPathBuilder {
public:
    uint8_t pad0[0x10];
    BSPathingSolution* spSolution;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& request);
};

class CombatNavmeshSearch {
public:
    uint8_t pad8[0x160];
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    const CombatPathingRequest& GetRequest() const { return *spRequest.pPtr; }
    uint8_t pad178[0x50];
    uint32_t eStatus;
    uint32_t pad1CC;

    CombatNavmeshSearch(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void Unused();
};

class CombatPathingGoalPolicyFlankDistant {
public:
    CombatNavmeshSearch* pSearch;
    NiPoint3 pos1;
    NiPoint3 pos2;
    uint64_t pad20;

    CombatPathingGoalPolicyFlankDistant() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* search) {
        pSearch = search;
        CombatPathingRequest* req = search->spRequest.pPtr;
        pos1 = req->pos1;
        pos2 = req->pos2;
        search->pBuilder->spSolution->fieldAD = true;
    }
};

class CombatPathingSearchPolicyStandard {
public:
    CombatNavmeshSearch* pSearch;
    void* field8;
    uint32_t field10;
    bool field14;
    uint8_t pad15[3];

    CombatPathingSearchPolicyStandard()
        : pSearch(0), field8(0), field10(0x10000), field14(false) {}

    void Setup(CombatNavmeshSearch* search);
};

template <typename BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float tunnelCost;
    bool flag1C;
    uint8_t pad1D[3];

    CombatPathingSearchPolicyTunnel() : tunnelCost(0.0f), flag1C(false) {}

    void Setup(CombatNavmeshSearch* search) {
        BasePolicy::Setup(search);
        const CombatPathingRequest& req = this->pSearch->GetRequest();
        tunnelCost = CombatTunnelPathController::CalculateTunnelCost(req);
        flag1C = false;
    }
};

template <typename GoalPolicy, typename SearchPolicy>
class CombatNavmeshSearchT
    : public CombatNavmeshSearch,
      public GoalPolicy,
      public SearchPolicy {
public:
    // src: PC_PDB_2019 0x1411221a0
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void Unused();
};

template <>
CombatNavmeshSearchT<
    CombatPathingGoalPolicyFlankDistant,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::
    CombatNavmeshSearchT(
        CombatPathBuilder* apBuilder,
        const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest.pPtr->Validate(this)) {
        eStatus = 2;
    }
    CombatPathingGoalPolicyFlankDistant::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace f4m_1411221a0

// @f4 0x141122280
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>   combatpathbuilder.inl:203
namespace f4m_141122290 {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};
class CombatNavmeshSearch;
class BSPathingRequest;
struct Point3 {
    float x, y, z;
};

class CombatPathingRequest {
public:
    // Slot names from the vtable symbols (CopyTo, UpdateRequest, and the CombatPathingRequestGeneric
    // SetupSearch overrides in slot 8). Slots 1, 3-6 are placeholders.
    virtual ~CombatPathingRequest();
    virtual void Slot1();
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);

    unsigned __int64 uiUnknown08;   // meaning unknown
    Point3 vUnknown10;              // meaning unknown
    unsigned int uiUnknown1C;       // meaning unknown
    unsigned __int64 uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // meaning unknown
    unsigned __int64 uiUnknown40, uiUnknown48, uiUnknown50;                // meaning unknown
    Point3 vUnknown58;              // meaning unknown
};

// Layout unknown; only the flag at +AD is written here.
class BSPathingSolution {
public:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    unsigned __int64 uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    unsigned __int64 uiUnknown90, uiUnknown98, uiUnknownA0;
    unsigned int uiUnknownA8;
    unsigned char ucUnknownAC;
    unsigned char ucUnknownAD;      // meaning unknown (set to 1)
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

// Field names and offsets are from the PDB.
class CombatPathBuilder : public IPathBuilder {
public:
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +08
    BSTSmartPointer<BSPathingSolution> spSolution;     // +10
};

// Size 0x1D0 is from the PDB (offset of the goal policy base); most members are unknown.
class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder,
                        const BSTSmartPointer<CombatPathingRequest>& arspRequest);
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    unsigned __int64 uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    unsigned __int64 uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    unsigned __int64 uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90;
    unsigned __int64 uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0;
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    unsigned __int64 uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    unsigned __int64 uiUnknown158, uiUnknown160;
    CombatPathBuilder* pBuilder;                       // +168 (the constructor stores apBuilder here)
    BSTSmartPointer<CombatPathingRequest> spRequest;   // +170 (inferred from use)
    unsigned __int64 uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    unsigned __int64 uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    unsigned int uiUnknown1C8;                         // +1C8 meaning unknown (set to 2)
    unsigned int uiUnknown1CC;
};

// Size 0x28 from the PDB base offsets (0x1D0 to 0x1F8).
class CombatPathingGoalPolicyFlankDistant {
public:
    CombatPathingGoalPolicyFlankDistant() : pSearch(0) {}
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        const CombatPathingRequest& rRequest = *apSearch->spRequest;
        vUnknown08 = rRequest.vUnknown10;
        vUnknown14 = rRequest.vUnknown58;
        apSearch->pBuilder->spSolution->ucUnknownAD = 1;
    }
    CombatNavmeshSearch* pSearch;
    Point3 vUnknown08;              // meaning unknown
    Point3 vUnknown14;              // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bUnknown10(false), bLargeCreature(false), bUnknown12(true), bUnknown13(false),
          bUnknown14(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    // Names from what Setup stores (guesses): +00 the search, +08 its request, +11 GetLargeCreature.
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bUnknown10;                // meaning unknown
    bool bLargeCreature;
    bool bUnknown12, bUnknown13, bUnknown14;   // request flag bits, meaning unknown
};

template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest);
};

// src: PC_PDB_2019 0x141122290
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>::
CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->SetupSearch(this))
        uiUnknown1C8 = 2;
    CombatPathingGoalPolicyFlankDistant::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace f4m_141122290

// @f4 0x141124160
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorCo   combatblackboard.inl:580
namespace f4m_141124170 {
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

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* BSTSingletonImplicit_QInstance();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* CombatStaticBlackboard_ctor(LayoutData8* object)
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
}   // namespace f4m_141124170

// @f4 0x141124300
// CombatBehaviorTreeFlankingMovement::CombatBehaviorTreeFlankingMovement   combatbehaviorflankingmovement.cpp:84
namespace f4m_141124310 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlankingMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlankingMovement (src: RTTI)
extern const void* const DAT_142d6b910[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "FlankingMovement": constructor of CombatBehaviorTreeFlankingMovement
CombatBehaviorTreeFlankingMovement* ConstructCombatBehaviorTreeFlankingMovement(CombatBehaviorTreeFlankingMovement* tree)
{
    CombatBehaviorTree_ctor(tree, "FlankingMovement");
    tree->vtable = DAT_142d6b910;
    return tree;
}
}   // namespace f4m_141124310

// @f4 0x1411263e0
// AutoRegisterCombatObject<CombatFlankingSearchData>::`scalar deleting destructor'
namespace f4m_1411263f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFlankingSearchData;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatFlankingSearchData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatFlankingSearchData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatFlankingSearchData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatFlankingSearchData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatFlankingSearchData@@@@)
template <>
class AutoRegisterCombatObject<CombatFlankingSearchData> : public AutoRegisterCreator<CombatFlankingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatFlankingSearchData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatFlankingSearchData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatFlankingSearchData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411263f0

// @f4 0x141128d10
// CombatFlankingSearchData::`scalar deleting destructor'
namespace f4m_141128d20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFlankingSearchData;

void CombatObjectBase_dtor(CombatFlankingSearchData* object);  // CombatFlankingSearchData's destructor

// src: RTTI (slot 0 of CombatFlankingSearchData's vtable, .?AVCombatFlankingSearchData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFlankingSearchData* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141128d20

// @f4 0x14112c400
// BSTDerivedCreator<CombatFlankingSearchData,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14112c410 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

class CombatFlankingSearchData : public NiRefObject {
public:
    virtual ~CombatFlankingSearchData();

    uint8_t unk10[0x50];
};

// Allocates a new flanking search record.
CombatFlankingSearchData* BSTDerivedCreator_Create_2() {
    return new CombatFlankingSearchData();
}
}   // namespace f4m_14112c410

// @f4 0x14112e940
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112e950 {
struct MainObject;

struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void CombatNavmeshSearchT_FinishSearch();
};

void MainObject::CombatNavmeshSearchT_FinishSearch()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e950

// @f4 0x14112e990
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112e9a0 {
struct MainObject;

struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(MainObject* mainObject);
};

struct Field3bObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[0x4];
    float unknown040;
};

struct Object200
{
    uint8_t unknown000[0x170];
    Field3bObject* unknown170;
};

struct MainObject
{
    uint8_t unknown000[0x170];
    VTableObject* unknown170;
    uint8_t unknown178[0x50];
    uint32_t unknown1c8;
    uint8_t unknown1cc[0x34];
    Object200* unknown200;

    void CombatNavmeshSearchT_FinishSearch_2();
};

void MainObject::CombatNavmeshSearchT_FinishSearch_2()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    Field3bObject* field = unknown200->unknown170;
    field->unknown03b &= 0xfc;
    field->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e9a0

// @f4 0x14112e9e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112e9f0 {
class OuterObject;

class PolymorphicObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void CombatNavmeshSearchT_FinishSearch_3();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::CombatNavmeshSearchT_FinishSearch_3()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112e9f0

// @f4 0x14112ea30
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_14112ea40 {
class OuterObject;

class PolymorphicObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual bool unknown050(OuterObject* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
    uint8_t unknown03c[4];
    float unknown040;
};

struct MidObject
{
    uint8_t unknown000[0x170];
    StateObject* unknown170;
};

class OuterObject
{
public:
    void CombatNavmeshSearchT_FinishSearch_4();

    uint8_t unknown000[0x170];
    PolymorphicObject* unknown170;
    uint8_t unknown178[0x50];
    int unknown1c8;
    uint8_t unknown1cc[0x3c];
    MidObject* unknown208;
};

void OuterObject::CombatNavmeshSearchT_FinishSearch_4()
{
    if (!unknown170->unknown050(this))
        unknown1c8 = 2;
    StateObject* state = unknown208->unknown170;
    state->unknown03b &= 0xfc;
    state->unknown040 = 3.402823466e+38f;
}
}   // namespace f4m_14112ea40

// @f4 0x14112fe00
// CombatFlankingSearchData::GetClassType   combatbehaviorflankingmovement.cpp:244
namespace f4m_14112fe10 {
// The registered class id and the one-time initialization guard.
extern uint32_t DAT_145ad9360;
extern uint32_t DAT_145ad9364;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetClassType()
{
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        DAT_145ad9360 = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return DAT_145ad9360;
}
}   // namespace f4m_14112fe10

// @f4 0x141130070
// CombatPathingGoalPolicyDistract::GetGoalLocation   combatbehaviorflankingmovement.cpp:1231
namespace f4m_141130080 {
// src: REASONED copies three fields from the referenced object into the output.
bool CopyThreeDwordsFromPointerAt28(const uint32_t* const* fields, uint32_t* dest) {
    const uint32_t* values = fields[5];
    dest[0] = values[13];
    dest[1] = values[14];
    dest[2] = values[15];
    return true;
}
}   // namespace f4m_141130080

// @f4 0x141130090
// CombatPathingGoalPolicyFlankDistant::GetGoalLocation   combatbehaviorflankingmovement.cpp:1088
namespace f4m_1411300a0 {
// Always false (a trivial override).
bool CombatPathingGoalPolicyFlankDistant_GetGoalLocation()
{
    return false;
}
}   // namespace f4m_1411300a0

// @f4 0x1411331f0
// CombatFlankingSearchData::GetObjectType   combatbehaviorflankingmovement.cpp:243
namespace f4m_141133200 {
// The registered class id and the one-time initialization guard.
extern uint32_t DAT_145ad9360;
extern uint32_t DAT_145ad9364;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetObjectType()
{
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        DAT_145ad9360 = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return DAT_145ad9360;
}
}   // namespace f4m_141133200

// @f4 0x141134520
// CombatPathingGoalPolicyFlank::IsGoal   combatbehaviorflankingmovement.cpp:348
namespace f4m_141134530 {
extern "C" bool CombatPathingGoalPolicyFindTargetLocation_IsGoal(void* self);

struct Cls_141134530 {
    void* vtable;
    uint8_t unk08[0x20];
    void* ptr28;
    void* ptr30;
};

struct Cls_141134530_aux {
    uint8_t unk00[0x68];
    uint32_t field68;
};

struct Cls_141134530_vt {
    uint8_t unk00[0x118];
    void* ptr118;
};

struct Cls_141134530_118 {
    uint8_t unk00[0x48];
    uint32_t field48;
};

struct Cls_141134530_58 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" uint32_t CombatPathingGoalPolicyFlank_IsGoal(Cls_141134530* self)
{
    uint32_t result = 0;
    void* p = self->ptr28;
    if (p != nullptr) {
        if (static_cast<Cls_141134530_aux*>(p)->field68 == 3) {
            result = 1;
        }
    } else {
        result = CombatPathingGoalPolicyFindTargetLocation_IsGoal(self) ? 1U : 0U;
    }
    if (result == 1) {
        Cls_141134530_vt* vt = static_cast<Cls_141134530_vt*>(self->vtable);
        Cls_141134530_58* r = static_cast<Cls_141134530_58*>(self->ptr30);
        Cls_141134530_118* q = static_cast<Cls_141134530_118*>(vt->ptr118);
        uint32_t v = q->field48 & 0xF;
        r->field58 = v;
    }
    return result;
}
}   // namespace f4m_141134530

// @f4 0x141134580
// CombatPathingGoalPolicyFlankDistant::IsGoal   combatbehaviorflankingmovement.cpp:1107
namespace f4m_141134590 {
struct BSFastNavmeshTriHandle
{
    const void* pNavmesh;
    uint16_t usTriangleIndex;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;
    uint32_t iLocationState;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

class CombatPathingGoalPolicy
{
public:
    uint64_t unk00;
};

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fFlankDistance;
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x141134590
bool CombatPathingGoalPolicyFlankDistant::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    NiPoint3 delta;
    delta.x = arNode.Position.x - GoalLocation.x;
    delta.y = arNode.Position.y - GoalLocation.y;
    delta.z = arNode.Position.z - GoalLocation.z;
    float distanceSq = delta.x * delta.x;
    distanceSq += delta.y * delta.y;
    distanceSq += delta.z * delta.z;
    bool result = false;
    __assume(distanceSq == distanceSq);
    if (distanceSq > fFlankDistance * fFlankDistance)
    {
        NiPoint3 direction;
        direction.x = StartLocation.x - GoalLocation.x;
        direction.z = StartLocation.z - GoalLocation.z;
        direction.y = StartLocation.y - GoalLocation.y;
        delta.y *= direction.y;
        delta.x *= direction.x;
        delta.z *= direction.z;
        if (!(delta.y + delta.x + delta.z >= 0.0f))
            result = true;
    }
    return result;
}
}   // namespace f4m_141134590

// @f4 0x141134750
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank> >::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_141134760 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode_141134760(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode_141134760, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode_141134760(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141134760

// @f4 0x141134810
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::IsGoalNode   combatpathbuilder.inl:465
namespace f4m_141134820 {
// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace f4m_141134820

// @f4 0x141134f30
// CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::LoadGame   combatpath.inl:207
namespace f4m_141134f40 {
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


struct SubRecord38
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(LoadSource* a_source);
void CombatPathingSearchPolicyFlank_LoadGame(SubRecord38* a_record, LoadSource* a_source);

class LoadedObject_141134f40;

void CombatPathRequest_LoadGame(LoadedObject_141134f40* a_object, LoadSource* a_source);

// Loads the first part through CombatPathRequest_LoadGame, then the object pointer at +0x30 and the record at +0x38 from the source.
class LoadedObject_141134f40
{
public:
	void CombatPathRequestGeneric_LoadGame(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
	SubRecord38            m_record;  // 38
};

void LoadedObject_141134f40::CombatPathRequestGeneric_LoadGame(LoadSource* a_source)
{
	CombatPathRequest_LoadGame(this, a_source);
	m_object = CombatObjectT_Load(a_source);
	CombatPathingSearchPolicyFlank_LoadGame(&m_record, a_source);
}
}   // namespace f4m_141134f40

// @f4 0x141134f90
// CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::LoadGame   combatpath.inl:207
namespace f4m_141134fa0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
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

// src: PC_PDB_2019 (CombatFlankingSearchData)
class CombatFlankingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;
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

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyFlank
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatFlankingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatFlankingSearchData> spSearchData;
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

// src: PC_PDB_2019 CombatPathingSearchPolicyFlank
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown141134fa0SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown141134fa0SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x141134fa0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141134fa0

// @f4 0x141135000
// CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::LoadGame   combatpath.inl:207
namespace f4m_141135010 {
uint64_t CombatPathRequest_LoadGame_2();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame_2(uint64_t arg1, uint64_t arg2)
{
    CombatPathRequest_LoadGame_2();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x28, 4, 4);
    return CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x30, arg2);
}
}   // namespace f4m_141135010

// @f4 0x141135230
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135240 {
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
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_3(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_3(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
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
}   // namespace f4m_141135240

// @f4 0x1411353a0
// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411353b0 {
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
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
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

// src: PC_PDB_2019 0x1411353b0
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

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_1411353b0

// @f4 0x141135720
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135730 {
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
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_LoadGame_2(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_3(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_3(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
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
}   // namespace f4m_141135730

// @f4 0x141135890
// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_1411358a0 {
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
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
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

// src: PC_PDB_2019 0x1411358a0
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

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_1411358a0

// @f4 0x141135c00
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_141135c10 {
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
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_3(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_3(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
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
}   // namespace f4m_141135c10

// @f4 0x141135d70
// CombatPathT<CombatCoveredPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141135d80 {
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
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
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

// src: PC_PDB_2019 0x141135d80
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

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_141135d80

// @f4 0x1411360e0
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>,CombatPathDestinationActor>::LoadGame   combatpath.inl:73
namespace f4m_1411360f0 {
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
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_3(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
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
    CombatPathRequestGeneric_LoadGame_3(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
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
}   // namespace f4m_1411360f0

// @f4 0x141136250
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>,CombatPathDestinationLocation>::LoadGame   combatpath.inl:73
namespace f4m_141136260 {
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
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyFlankDistant)
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&StartLocation, sizeof(StartLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&GoalLocation, sizeof(GoalLocation), sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&fFlankDistance, sizeof(fFlankDistance), sizeof(fFlankDistance));
    }

    NiPoint3 StartLocation;         // 08
    NiPoint3 GoalLocation;          // 14
    float fFlankDistance;           // 20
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

// src: PC_PDB_2019 0x141136260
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

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>;
}   // namespace f4m_141136260

// @f4 0x141136400
// CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_141136410 {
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
class Unknown141136410HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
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
struct Unknown141136410SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown141136410SmallArray Actors;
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
    Unknown141136410HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class BGSLoadGameBuffer;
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

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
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

// src: PC_PDB_2019 (CombatFlankingSearchData)
class CombatFlankingSearchData : public CombatObject {
};

// Goal policy: distract the target.  src: PC_PDB_2019 CombatPathingGoalPolicyDistract
class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicyLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        spSearchData = static_cast<CombatFlankingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatFlankingSearchData> spSearchData;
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

class CombatTargetLocationSearch;

// A BSTHashMap<unsigned int, BSTTuple<unsigned char, bool> > on the default scatter table.  src: PC_PDB_2019 (BSTHashMap layout)
struct Unknown141136410NodeMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

// Search policy: a flanking search.  src: PC_PDB_2019 CombatPathingSearchPolicyFlank
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatFlankingSearchData> spSearchData;
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
    Unknown141136410NodeMap NodeMap;
};

// Search policy: a distracting search.  src: PC_PDB_2019 CombatPathingSearchPolicyDistract
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x141136410
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141136410

// @f4 0x141136470
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_141136480 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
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

// src: PC_PDB_2019 (CombatFlankingSearchData)
class CombatFlankingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class BSNavmesh;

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
class Unknown141136480HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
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
struct Unknown141136480SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown141136480SmallArray Actors;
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
    Unknown141136480HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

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

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyFlank
class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatFlankingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatFlankingSearchData> spSearchData;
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

// src: PC_PDB_2019 CombatPathingSearchPolicyFlank
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x141136480
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141136480

// @f4 0x1411364f0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::LoadGame   combatpathingrequestgeneric.inl:73
namespace f4m_141136500 {
uint64_t CombatPathingRequest_LoadGame();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathingRequestGeneric_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatPathingRequest_LoadGame();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x170, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x17c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x188, 4, 4);
    return CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x190, arg2);
}
}   // namespace f4m_141136500

// @f4 0x141136570
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlankingMovement,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_141136580 {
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
}   // namespace f4m_141136580

// @f4 0x141136f90
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::SaveGame   combatbehaviortreenode.inl:357
namespace f4m_141136fa0 {
struct Object
{
    uint8_t* base;
    uint8_t unknown008[0x118];
    uint32_t offset120;
};

void CombatStaticBlackboard_SaveGame(void* entry, void* target);
void CombatObjectT_Save(void* target, void* value);

void CombatBehaviorTreeCreateContextNode_SaveGame(Object* object, Object* source, void* target)
{
    void* entry = source->base + source->offset120;
    CombatStaticBlackboard_SaveGame(entry, target);
    CombatObjectT_Save(target, *(void**)entry);
}
}   // namespace f4m_141136fa0

// @f4 0x141136fd0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141136fe0 {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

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
class CombatBehaviorChase {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    CombatObject* combatObject10;
    CombatObject* combatObject18;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorChase's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorChase* object = thread->GetObject<CombatBehaviorChase>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject18);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject08);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save(buffer, object->combatObject10);
}
}   // namespace f4m_141136fe0

// @f4 0x141137020
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141137030 {
extern "C" void CombatObjectT_Save(void* self, void* ptr);
extern "C" void AITimer_SaveGame(void* self, void* ptr);

struct Cls_141137030 {
    uint8_t unk00[0x120];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame(Cls_141137030* self, void* arg2, void* arg3)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg2);
    uint8_t* p = base + *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(p));
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(p + 8));
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(p + 0x10));
    AITimer_SaveGame(p + 0x18, arg3);
}
}   // namespace f4m_141137030

// @f4 0x141137070
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141137080 {
extern "C" void CombatObjectT_Save(void* self, void* ptr);

struct Cls_141137080 {
    uint8_t unk00[0x120];
    uint32_t offset;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_2(Cls_141137080* self, void* arg, void* out)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg);
    uint8_t* p = base + *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x120);
    CombatObjectT_Save(out, *reinterpret_cast<void**>(p));
    CombatObjectT_Save(out, *reinterpret_cast<void**>(p + 8));
    CombatObjectT_Save(out, *reinterpret_cast<void**>(p + 0x10));
    CombatObjectT_Save(out, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace f4m_141137080

// @f4 0x1411370c0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_1411370d0 {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct FrameSaveStack {
    uint8_t* data;          // 00
    uint8_t unk08[0x118];
    uint32_t frame;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class FrameSaveStream;
void CombatObjectT_Save(FrameSaveStream* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save(FrameSaveStream* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_SaveGame_3(void* owner, FrameSaveStack* stack, FrameSaveStream* stream)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(stack->data + stack->frame);
    CombatObjectT_Save(stream, entry->first);
    CombatObjectT_Save(stream, entry->second);
}
}   // namespace f4m_1411370d0

// @f4 0x141137100
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>::SaveGame   combatbehaviortreenode.inl:59
namespace f4m_141137110 {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_4(void* self, void* arg2, void* arg3)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint8_t**>(arg2)) + offset;
    AITimer_SaveGame(obj + 8, arg3);
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(obj));
    CombatObjectT_Save(arg3, *reinterpret_cast<void**>(obj + 0x10));
}
}   // namespace f4m_141137110

// @f4 0x141137290
// CombatPathRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::SaveGame   combatpath.inl:196
namespace f4m_1411372a0 {
struct RefObject_1411372a0
{
    virtual void Release(int flags) = 0;
    long refCount;                          
};

struct Local_1411372a0;

struct LocalVtable_1411372a0
{
    void* unk00;                            
    void* unk08;                            
    void* unk10;                            
    void* unk18;                            
    void* unk20;                            
    void* unk28;                            
    void* unk30;                            
    void* unk38;                            
    void* unk40;                            
    void* unk48;                            
    void* unk50;                            
    void* unk58;                            
    void (*unk60)(Local_1411372a0* self, RefObject_1411372a0** slot); 
};

struct Local_1411372a0
{
    LocalVtable_1411372a0* vtable;          
    uint64_t unk08;                         
};

struct Object_1411372a0
{
    RefObject_1411372a0* ptr;               
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    void* unk30;                            
    void* unk38;                            
    uint64_t unk40;                         
    uint64_t unk48;                         
    void* unk50;                            
    void* unk58;                            
};

void PathingStreamSaveGame_ctor(Local_1411372a0* local);
void PathingStreamSaveGame_dtor(Local_1411372a0* local);
void CombatObjectT_Save(void* context, void* value);
void CombatPathingSearchPolicyStandard_SaveGame(void* field, void* context);

void CombatPathRequestGeneric_SaveGame(Object_1411372a0* object, void* context)
{
    {
        Local_1411372a0 local;
        PathingStreamSaveGame_ctor(&local);

        RefObject_1411372a0* slot = object->ptr;
        if (slot != 0)
            _InterlockedIncrement(&slot->refCount);

        local.vtable->unk60(&local, &slot);

        RefObject_1411372a0* released = slot;
        if (released != 0 && _InterlockedDecrement(&released->refCount) == 0)
            released->Release(1);

        PathingStreamSaveGame_dtor(&local);
    }

    CombatObjectT_Save(context, object->unk30);
    CombatPathingSearchPolicyStandard_SaveGame(&object->unk38, context);
    CombatObjectT_Save(context, object->unk58);
    return CombatObjectT_Save(context, object->unk50);
}
}   // namespace f4m_1411372a0

// @f4 0x141137ea0
// CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_141137eb0 {
struct Object;

struct Member198_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x190];
	unsigned __int64 u190;
	Member198_Object k198;
	unsigned __int64 u1b0;
	unsigned __int64 u1b8;
};

void CombatPathingRequest_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void CombatPathingSearchPolicyStandard_SaveGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u190);
	CombatPathingSearchPolicyStandard_SaveGame(&apThis->k198, auiArg1);
	CombatObjectT_Save(auiArg1, apThis->u1b8);
	CombatObjectT_Save(auiArg1, apThis->u1b0);
}
}   // namespace f4m_141137eb0

// @f4 0x141137f00
// CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank,CombatPathingSearchPolicyFlank>::SaveGame   combatpathingrequestgeneric.inl:62
namespace f4m_141137f10 {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void CombatPathingRequest_SaveGame(const void* self, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingGoalPolicyFindTargetLocation_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatObjectT_Save(BGSSaveGameBuffer* buf, void* ptr);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

class CombatPathingGoalPolicyFlank {
public:
    uint8_t base[0x30];
    void* obj;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindTargetLocation_SaveGame(base, buf);
        CombatObjectT_Save(buf, obj);
    }
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t base[0x18];
    void* obj1;
    void* obj2;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
        CombatObjectT_Save(buf, obj2);
        CombatObjectT_Save(buf, obj1);
    }
};

template <class GoalT, class SearchT>
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void SaveGame_141137f10(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::SaveGame_141137f10(BGSSaveGameBuffer* buf) const {
    CombatPathingRequest_SaveGame(this, buf);
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace f4m_141137f10

// @f4 0x141138080
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::Search   combatpathbuilder.inl:305
namespace f4m_141138090 {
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

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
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

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    DistractTarget* pTarget;
    DistractHelper* pHelper;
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

// src: PC_PDB_2019 0x141138090
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::Search()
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
                NiPoint3 goalLocation = this->pTarget->Location;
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace f4m_141138090

// @f4 0x141138340
// CombatNavmeshSearchT<CombatPathingGoalPolicyDistract,CombatPathingSearchPolicyDistract>::Search   combatpathbuilder.inl:305
namespace f4m_141138350 {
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

struct DistractTarget {
    uint8_t unk00[0x34];
    NiPoint3 Location; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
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

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    DistractTarget* pTarget;
    DistractHelper* pHelper;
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

// src: PC_PDB_2019 0x141138350
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >::Search()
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
                NiPoint3 goalLocation = this->pTarget->Location;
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace f4m_141138350

// @f4 0x141138c20
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_141138c30 {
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

class CombatPathingGoalPolicyFlankDistant {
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

// src: PC_PDB_2019 0x141138c30
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace f4m_141138c30

// @f4 0x141138d90
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_141138da0 {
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

class CombatPathingGoalPolicyFlankDistant {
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

// src: PC_PDB_2019 0x141138da0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace f4m_141138da0

// @f4 0x1411396f0
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::Setup   combattunnelpath.inl:20
namespace f4m_141139700 {
// src: PC_PDB_2019 0x141139700 (declaration types; members are read and written at byte offsets)

extern float DAT_14371f6a0;
float CombatTunnelPathController_CalculateTunnelCost(uint8_t*);
void CombatFlankingSearchData_Setup(uint8_t*, uint8_t*, uint8_t*);
void CombatPathingSearchPolicyFlank_Setup(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyTunnel_Setup(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    float r2;
    CombatPathingSearchPolicyFlank_Setup(self, a1);
    CombatFlankingSearchData_Setup((uint8_t*)*(uint64_t*)(self + 0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x168) + (uint64_t)0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x170) + (uint64_t)0x58));
    CombatPathingSearchPolicyFlank_Setup(self, a1);
    *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x44) = DAT_14371f6a0;
    t0 = *(uint64_t*)(self);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x170);
    r2 = CombatTunnelPathController_CalculateTunnelCost((uint8_t*)t1);
    *(uint8_t*)(self + 0x5c) = (uint8_t)0x0;
    *(float*)(self + 0x58) = r2;
}
}   // namespace f4m_141139700

// @f4 0x1411397b0
// CombatPathingSearchPolicyDistract::Setup   combatbehaviorflankingmovement.cpp:1282
namespace f4m_1411397c0 {
extern "C" void CombatPathingSearchPolicyFlank_Setup(void* self, void* arg);
extern "C" void CombatFlankingSearchData_Setup(void* a, void* b, void* c);
extern "C" float DAT_14371f6a0;

struct Cls_1411397c0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void CombatPathingSearchPolicyDistract_Setup(Cls_1411397c0* self, void* arg)
{
    CombatPathingSearchPolicyFlank_Setup(self, arg);
    void* v0 = self->unk00;
    void* v18 = self->unk18;
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x170);
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x168);
    rdx = reinterpret_cast<uint8_t*>(rdx) + 0x18;
    r8 = reinterpret_cast<uint8_t*>(r8) + 0x58;
    CombatFlankingSearchData_Setup(v18, rdx, r8);
    CombatPathingSearchPolicyFlank_Setup(self, arg);
    void* rax = self->unk18;
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0x44) = DAT_14371f6a0;
}
}   // namespace f4m_1411397c0

// @f4 0x142abd650
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abd660 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142abd660

// @f4 0x142abd750
// `dynamic initializer for 'FlankingMovementTree''   combatbehaviorflankingmovement.cpp:112
namespace f4m_142abd760 {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlankingMovement {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFlankingMovement FlankingMovementTree_f;
// vtable of CombatBehaviorTreeFlankingMovement (src: RTTI)
extern const void* const DAT_142d6b910[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void destroy_FlankingMovementTree();
int atexit_f(void (*func)());

// src: RTTI + STRING "FlankingMovement": dynamic initializer of the global CombatBehaviorTreeFlankingMovement
void InitCombatBehaviorTreeFlankingMovement()
{
    CombatBehaviorTree_ctor(&FlankingMovementTree_f, "FlankingMovement");
    FlankingMovementTree_f.vtable = DAT_142d6b910;
    atexit_f(destroy_FlankingMovementTree);
}
}   // namespace f4m_142abd760

// @f4 0x142abd790
// `dynamic initializer for 'autoRegisterCombatPathDistract''   combatbehaviorflankingmovement.cpp:1409
namespace f4m_142abd7a0 {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType();
void AutoRegisterSmartPtrDerivedPathingType_ctor(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathDistract();

extern StaticSlot autoRegisterCombatPathDistract_f;
extern StaticSlot DAT_145ad9310;
extern StaticSlot DAT_145ad9318;
extern StaticSlot DAT_145ad9320;
extern StaticSlot DAT_145ad9328;
extern StaticSlot DAT_145ad9330;
extern char DAT_142d6c5e8;
extern char DAT_142d6c608;
extern char DAT_142d6c620;
extern char DAT_142d6c640;
extern char DAT_142d6c660;
extern char DAT_142d6c680;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathDistract() {
    AutoRegisterSmartPtrDerivedPathingType_ctor(&autoRegisterCombatPathDistract_f, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor(&DAT_145ad9310, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor(&DAT_145ad9318);
    autoRegisterCombatPathDistract_f.vtable = &DAT_142d6c5e8;
    DAT_145ad9310.vtable = &DAT_142d6c608;
    DAT_145ad9318.vtable = &DAT_142d6c620;
    DAT_145ad9320.vtable = &DAT_142d6c640;
    DAT_145ad9328.vtable = &DAT_142d6c660;
    DAT_145ad9330.vtable = &DAT_142d6c680;
    atexit_f(destroy_autoRegisterCombatPathDistract);
}
}   // namespace f4m_142abd7a0

// @f4 0x142abd830
// `dynamic initializer for 'autoRegisterCombatPathFlank''   combatbehaviorflankingmovement.cpp:794
namespace f4m_142abd840 {
// Registers the combat-pathing request specialization whose goal/selection/destination
// policies are all the flanking variants.  src: RTTI 0x1437d4f40

extern "C" {
extern void* autoRegisterCombatPathFlank_f;
extern void* DAT_145ad92b0;
extern void* DAT_145ad92b8;
extern void* DAT_145ad92c0;
extern void* DAT_145ad92c8;
extern void* DAT_145ad92d0;
extern char DAT_142d6bdd8[];
extern char DAT_142d6bdf8[];
extern char DAT_142d6be10[];
extern char DAT_142d6be30[];
extern char DAT_142d6be50[];
extern char DAT_142d6be70[];
extern char destroy_autoRegisterCombatPathFlank[];

unsigned int CombatPathingRequestGeneric_GetClassType_2();
void AutoRegisterSmartPtrDerivedPathingType_ctor_2(void* slot, unsigned int id);
void AutoRegisterPathBuilderFactory_ctor_2(void* slot, unsigned int id);
void AutoRegisterCombatPathingRequestGenericPath_ctor_2(void* slot);
void atexit_f(void* instance);
}

void init_autoRegisterCombatPathFlank()
{
    unsigned int firstId = CombatPathingRequestGeneric_GetClassType_2();
    AutoRegisterSmartPtrDerivedPathingType_ctor_2(&autoRegisterCombatPathFlank_f, firstId);
    unsigned int secondId = CombatPathingRequestGeneric_GetClassType_2();
    AutoRegisterPathBuilderFactory_ctor_2(&DAT_145ad92b0, secondId);
    AutoRegisterCombatPathingRequestGenericPath_ctor_2(&DAT_145ad92b8);

    autoRegisterCombatPathFlank_f = DAT_142d6bdd8;
    DAT_145ad92b0 = DAT_142d6bdf8;
    DAT_145ad92b8 = DAT_142d6be10;
    DAT_145ad92c0 = DAT_142d6be30;
    DAT_145ad92c8 = DAT_142d6be50;
    DAT_145ad92d0 = DAT_142d6be70;

    atexit_f(&destroy_autoRegisterCombatPathFlank);
}
}   // namespace f4m_142abd840

// @f4 0x142abd8d0
// `dynamic initializer for 'autoRegisterCombatPathingGoalPolicyFlankDistant''   combatbehaviorflankingmovement.cpp:1101
namespace f4m_142abd8e0 {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_3();
void AutoRegisterSmartPtrDerivedPathingType_ctor_3(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_3(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_3(StaticSlot* slot);
int atexit_f(void (*callback)());
void destroy_autoRegisterCombatPathingGoalPolicyFlankDistant();

extern StaticSlot autoRegisterCombatPathingGoalPolicyFlankDistant_f;
extern StaticSlot DAT_145ad92e0;
extern StaticSlot DAT_145ad92e8;
extern StaticSlot DAT_145ad92f0;
extern StaticSlot DAT_145ad92f8;
extern StaticSlot DAT_145ad9300;
extern char DAT_142d6c1d0;
extern char DAT_142d6c1f0;
extern char DAT_142d6c208;
extern char DAT_142d6c228;
extern char DAT_142d6c248;
extern char DAT_142d6c268;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingGoalPolicyFlankDistant() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_3(&autoRegisterCombatPathingGoalPolicyFlankDistant_f, CombatPathingRequestGeneric_GetClassType_3());
    AutoRegisterPathBuilderFactory_ctor_3(&DAT_145ad92e0, CombatPathingRequestGeneric_GetClassType_3());
    AutoRegisterCombatPathingRequestGenericPath_ctor_3(&DAT_145ad92e8);
    autoRegisterCombatPathingGoalPolicyFlankDistant_f.vtable = &DAT_142d6c1d0;
    DAT_145ad92e0.vtable = &DAT_142d6c1f0;
    DAT_145ad92e8.vtable = &DAT_142d6c208;
    DAT_145ad92f0.vtable = &DAT_142d6c228;
    DAT_145ad92f8.vtable = &DAT_142d6c248;
    DAT_145ad9300.vtable = &DAT_142d6c268;
    atexit_f(destroy_autoRegisterCombatPathingGoalPolicyFlankDistant);
}
}   // namespace f4m_142abd8e0

// @f4 0x142abd970
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142abd980 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142abd980

// @f4 0x142abd9f0
// `dynamic initializer for 'registerCombatFlankingSearchData''   combatbehaviorflankingmovement.cpp:260
namespace f4m_142abda00 {
struct GlobalObject;
extern GlobalObject registerCombatFlankingSearchData_f;
void AutoRegisterCombatObject_ctor_13(GlobalObject* object);
void destroy_registerCombatFlankingSearchData();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatFlankingSearchData()
{
    AutoRegisterCombatObject_ctor_13(&registerCombatFlankingSearchData_f);
    return atexit_f(destroy_registerCombatFlankingSearchData);
}
}   // namespace f4m_142abda00

// @f4 0x142abda10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142abda20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad9354;
extern float DAT_145ad9358;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad9354 = fBS2HkScaleSC_f;
	DAT_145ad9358 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142abda20

// @f4 0x142abda40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142abda50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad9344;
extern float DAT_145ad9348;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad9344 = fHk2BSScaleSC;
	DAT_145ad9348 = fHk2BSScaleSC;
}
}   // namespace f4m_142abda50

// @f4 0x142bec210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bec220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bec220

// @f4 0x142bec220
// `dynamic atexit destructor for 'FlankingMovementTree''
namespace f4m_142bec230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlankingMovementTree_f;
void CombatBehaviorTree_dtor(void *object);

void destroy_FlankingMovementTree_2() { CombatBehaviorTree_dtor(&FlankingMovementTree_f); }
}   // namespace f4m_142bec230

// @f4 0x142bec230
// `dynamic atexit destructor for 'autoRegisterCombatPathDistract''
namespace f4m_142bec240 {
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
extern CreatorRegistrations autoRegisterCombatPathDistract_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathDistract()
{
    autoRegisterCombatPathDistract_f.~CreatorRegistrations();
}
}   // namespace f4m_142bec240

// @f4 0x142bec270
// `dynamic atexit destructor for 'autoRegisterCombatPathFlank''
namespace f4m_142bec280 {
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
extern CreatorRegistrations autoRegisterCombatPathFlank_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathFlank_2()
{
    autoRegisterCombatPathFlank_f.~CreatorRegistrations();
}
}   // namespace f4m_142bec280

// @f4 0x142bec2b0
// `dynamic atexit destructor for 'autoRegisterCombatPathingGoalPolicyFlankDistant''
namespace f4m_142bec2c0 {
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
extern CreatorRegistrations autoRegisterCombatPathingGoalPolicyFlankDistant_f;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_autoRegisterCombatPathingGoalPolicyFlankDistant()
{
    autoRegisterCombatPathingGoalPolicyFlankDistant_f.~CreatorRegistrations();
}
}   // namespace f4m_142bec2c0

// @f4 0x142bec350
// `dynamic atexit destructor for 'registerCombatFlankingSearchData''
namespace f4m_142bec360 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* registerCombatFlankingSearchData_f;

void destroy_registerCombatFlankingSearchData()
{
    registerCombatFlankingSearchData_f = &DAT_142d096b8;
}
}   // namespace f4m_142bec360
