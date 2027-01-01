#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424e7d20
// MovementHandlerArbiter::MovementHandlerArbiter   movementhandlerarbiter.cpp:83
namespace f4m_1424e7d30 {
extern const void* DAT_14302ec18;

class MovementArbiter {
public:
    uint8_t data[0x18];
};

class IMovementHandlerAgent;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

template <class T, class U>
class IMovementAgentDataTracker;

extern void MovementArbiter_ctor(void* arbiter);
extern void BSTArrayHeapAllocator_ctor(void* allocator);
extern void BSTArrayBase_ctor(void* arrayBase);
extern IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* BSTSingletonImplicit_QInstance();
extern IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* BSTSingletonImplicit_QInstance_2();

class MovementHandlerArbiter : public MovementArbiter {
public:
    uint8_t State[0x2c];
    uint32_t MyID;
    uint8_t pAgentsA[0x18];
    void* pRegisterInterface;
    uint8_t spDebugGeometry[8];
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;

    MovementHandlerArbiter();
};

// src: PC_PDB_2019 0x1424e7d30
MovementHandlerArbiter::MovementHandlerArbiter()
{
    void* pAgents = pAgentsA;
    MovementArbiter_ctor(this);
    const void* vtable = &DAT_14302ec18;
    MyID = 0;
    *reinterpret_cast<const void**>(this) = vtable;
    BSTArrayHeapAllocator_ctor(pAgents);
    BSTArrayBase_ctor(static_cast<char*>(pAgents) + 0x10);
    *reinterpret_cast<void**>(static_cast<char*>(pAgents) + 0x18) = nullptr;
    *reinterpret_cast<void**>(static_cast<char*>(pAgents) + 0x20) = nullptr;
    pInDataTracker = BSTSingletonImplicit_QInstance();
    pOutDataTracker = BSTSingletonImplicit_QInstance_2();
}
}   // namespace f4m_1424e7d30

// @f4 0x1424e7d90
// MovementHandlerArbiter::~MovementHandlerArbiter   movementhandlerarbiter.cpp:89
namespace f4m_1424e7da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x8];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_14302ec18[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MovementArbiter_dtor(Object*);

void MovementHandlerArbiter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14302ec18;
    if (apArg1->m60 != 0)
    {
        apArg1->m60 = 0;
    }
    if (apArg1->m68 != 0)
    {
        Object2* value = apArg1->m68;
        long count0 = _InterlockedDecrement((long*)&apArg1->m68->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m48 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m48);
        apArg1->m58 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m58);
    BSTArrayHeapAllocator_dtor(&apArg1->m48);
    MovementArbiter_dtor(apArg1);
}
}   // namespace f4m_1424e7da0

// @f4 0x1424e7e10
// MovementHandlerArbiter::GetPipelineStage   movementhandlerarbiter.cpp:103
namespace f4m_1424e7e20 {
extern char IMovementHandlerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementHandlerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementHandlerArbiter_GetPipelineStage() const
{
    return &IMovementHandlerAgent_StageString;
}
}   // namespace f4m_1424e7e20

// @f4 0x1424e7e20
// MovementHandlerArbiter::GetArbiterType   movementhandlerarbiter.cpp:113
namespace f4m_1424e7e30 {
extern int DAT_146594640;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementHandlerArbiter_GetArbiterType()
{
    if ((DAT_146594640 & 1) == 0)
    {
        DAT_146594640 = DAT_146594640 | 1;
        BSFixedString_ctor(typeString_f, "Handler Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424e7e30

// @f4 0x1424e7e80
// MovementHandlerArbiter::QClassArbiterType   movementhandlerarbiter.cpp:123
namespace f4m_1424e7e90 {
extern int DAT_146594640;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementHandlerArbiter_QClassArbiterType()
{
    if ((DAT_146594640 & 1) == 0)
    {
        DAT_146594640 = DAT_146594640 | 1;
        BSFixedString_ctor(typeString_f, "Handler Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424e7e90

// @f4 0x1424e7ee0
// MovementHandlerArbiter::GetArbiterSaveType   movementhandlerarbiter.cpp:132
namespace f4m_1424e7ef0 {
class MovementHandlerArbiter;

bool MovementHandlerArbiter_GetArbiterSaveType(const MovementHandlerArbiter*)
{
    return false;
}
}   // namespace f4m_1424e7ef0

// @f4 0x1424e7ef0
// MovementHandlerArbiter::QClassArbiterSaveType   movementhandlerarbiter.cpp:140
namespace f4m_1424e7f00 {
// Always false (a trivial override).
bool MovementHandlerArbiter_QClassArbiterSaveType()
{
    return false;
}
}   // namespace f4m_1424e7f00

// @f4 0x1424e7f00
// MovementHandlerArbiter::RegisterWithController   movementhandlerarbiter.cpp:148
namespace f4m_1424e7f10 {
struct UnkObject {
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
    void* unk60;
};

void MovementHandlerArbiter_RegisterWithController(UnkObject* self, void* value) {
    self->unk60 = value;
}
}   // namespace f4m_1424e7f10

// @f4 0x1424e7f10
// MovementHandlerArbiter::UnregisterWithController   movementhandlerarbiter.cpp:158
namespace f4m_1424e7f20 {
struct Obj {
    char m_pad_0x0[0x60];
    void* m_value;
};

void MovementHandlerArbiter_UnregisterWithController(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_1424e7f20

// @f4 0x1424e7f30
// MovementHandlerArbiter::Activate   movementhandlerarbiter.cpp:179
namespace f4m_1424e7f40 {
class MovementHandlerArbiter;

struct Source_1424e7f40 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementHandlerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x44.
void MovementHandlerArbiter_Activate(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x44) = (*reinterpret_cast<Source_1424e7f40**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424e7f40

// @f4 0x1424e7f60
// MovementHandlerArbiter::Init   movementhandlerarbiter.cpp:200
namespace f4m_1424e7f70 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    void* heap;
    BSFixedString* data;
    uint32_t capacity;
};

struct NameArray_1424e7f70 : BSScrapArrayAllocator {
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArray_SetSize(NameArray_1424e7f70* array, uint32_t count) throw();

struct MovementHandler_1424e7f70;
bool FindAgentByType_f(MovementHandler_1424e7f70* handler, const BSFixedString* name) throw();

class NameSource_1424e7f70 {
public:
    virtual void Read(BSFixedString* name) = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual void GetCount(uint32_t* count) = 0;
};

template <class T>
inline void Swap_1424e7f70(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
struct PtrArray_1424e7f70 : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](uint32_t i) { T* d = (T*)data; return d[i]; }
};

class MovementHandlerArbiter {
public:
    void MovementHandlerArbiter_Init(NameSource_1424e7f70* source);

    unsigned char pad00[0x48];
    PtrArray_1424e7f70<MovementHandler_1424e7f70*> handlers;   // 0x48
};


void MovementHandlerArbiter::MovementHandlerArbiter_Init(NameSource_1424e7f70* source)
{
    NameArray_1424e7f70 names;
    names.heap = 0;
    names.data = 0;
    names.capacity = 0;
    BSTArrayBase_ctor(&names.base);

    uint32_t count;
    source->GetCount(&count);
    BSTArray_SetSize(&names, count);
    for (uint32_t i = 0; i < count; ++i)
        source->Read(&names.data[i]);

    for (uint32_t i = 0; i < names.base.size; ++i) {
        uint32_t found = 0xffffffff;
        uint32_t n = handlers.size;
        BSFixedString* data = names.data;
        for (uint32_t j = i; j < n && found == 0xffffffff; ++j) {
            if (FindAgentByType_f(handlers[j], &data[i]))
                found = j;
        }
        if (found != 0xffffffff)
            Swap_1424e7f70(handlers[found], handlers[i]);
    }

    if (names.data) {
        uint32_t size = names.base.size;
        if (size) {
            BSFixedString* e = names.data;
            uint64_t n = size;
            do {
                e->~BSFixedString();
                ++e;
            } while (--n);
        }
        names.Deallocate();
        names.base.size = 0;
    }
    BSTArrayBase_dtor(&names.base);
}
}   // namespace f4m_1424e7f70

// @f4 0x1424e80d0
// MovementHandlerArbiter::UpdateSmallDelta   movementhandlerarbiter.cpp:222
namespace f4m_1424e80e0 {
class MovementHandlerArbiter;

void MovementHandlerArbiter_UpdateSmallDelta(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x10 and +0xF0) on to MovementHandlerArbiter_UpdateSmallDelta.
void MovementHandlerArbiter_UpdateSmallDelta_2(MovementHandlerArbiter* object, char* record)
{
    MovementHandlerArbiter_UpdateSmallDelta(object, record + 0x10, record + 0xF0);
}
}   // namespace f4m_1424e80e0

// @f4 0x1424e80f0
// MovementHandlerArbiter::UpdateLargeDelta   movementhandlerarbiter.cpp:231
namespace f4m_1424e8100 {
class MovementHandlerArbiter;

void MovementHandlerArbiter_UpdateLargeDelta(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 9 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xC and +0x20) on to MovementHandlerArbiter_UpdateLargeDelta.
void MovementHandlerArbiter_UpdateLargeDelta_2(MovementHandlerArbiter* object, char* record)
{
    MovementHandlerArbiter_UpdateLargeDelta(object, record + 0xC, record + 0x20);
}
}   // namespace f4m_1424e8100

// @f4 0x1424e8110
// MovementHandlerArbiter::AddAgent   movementhandlerarbiter.cpp:307
namespace f4m_1424e8120 {
class IMovementHandlerAgent;
class MovementInterfaceType;

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void* UnknownVirtual08();
    virtual void* UnknownVirtual10();
    virtual IMovementHandlerAgent* QueryInterface(const MovementInterfaceType& arType);   // slot 3 (name is a guess)
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount {};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const MovementInterfaceType& GetAgentInterfaceType() const;   // slot 1 (name is a guess)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Push(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

class MovementHandlerArbiter : public MovementArbiter {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t uiUnknown18;   // 0x18, start of State (meaning unknown)
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint32_t uiUnknown40;
    uint32_t MyID;          // 0x44
    BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator> pAgentsA;   // 0x48
};

// src: PC_PDB_2019 0x1424e8120
bool MovementHandlerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementHandlerAgent* pHandler = aspAgent->QueryInterface(GetAgentInterfaceType());
        bAdded = pHandler != 0;
        if (bAdded)
            pAgentsA.Push(pHandler);
    }
    return bAdded;
}
}   // namespace f4m_1424e8120

// @f4 0x1424e81d0
// MovementHandlerArbiter::RemoveAgent   movementhandlerarbiter.cpp:333
namespace f4m_1424e81e0 {
struct Holder_1424e81e0 {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void* GetKey(void* id);
};

struct Obj_1424e81e0 {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x40];
    void** data;
    uint32_t capacity;
    uint32_t unk54;
    BSTArrayBase base;
};

bool MovementHandlerArbiter_RemoveAgent(Obj_1424e81e0* obj, Holder_1424e81e0** h) {
    bool ok = false;
    Holder_1424e81e0* p = *h;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->data[i] == key) {
                    idx = (int32_t)i;
                }
            }
            if (size == 1) {
                if (obj->data) {
                    obj->base.size = 0;
                }
            } else {
                obj->base.MoveItems(obj->data, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(void*));
                obj->base.size--;
            }
        }
    }
    return ok;
}
}   // namespace f4m_1424e81e0

// @f4 0x1424e82b0
// MovementHandlerArbiter::RemoveAllAgents   movementhandlerarbiter.cpp:358
namespace f4m_1424e82c0 {
class MovementHandlerArbiter;

// src: RTTI (slot 17 of MovementHandlerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0x58 when the pointer at +0x48 is set.
void MovementHandlerArbiter_RemoveAllAgents(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x48)) {
        *reinterpret_cast<unsigned int*>(bytes + 0x58) = 0;
    }
}
}   // namespace f4m_1424e82c0

// @f4 0x1424e82d0
// MovementHandlerArbiter::SaveGame   movementhandlerarbiter.cpp:455
namespace f4m_1424e82e0 {
class MovementHandlerArbiter;

void MovementHandlerArbiter_SaveGame(MovementHandlerArbiter*)
{
}
}   // namespace f4m_1424e82e0

// @f4 0x1424e82e0
// MovementHandlerArbiter::LoadGame   movementhandlerarbiter.cpp:463
namespace f4m_1424e82f0 {
class MovementHandlerArbiter;

void MovementHandlerArbiter_LoadGame(MovementHandlerArbiter*)
{
}
}   // namespace f4m_1424e82f0

// @f4 0x1424e82f0
// MovementHandlerArbiter::SetInDataTracker   movementhandlerarbiter.cpp:470
namespace f4m_1424e8300 {
struct UnkObject {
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
    void* unk70;
};

void MovementHandlerArbiter_SetInDataTracker(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1424e8300

// @f4 0x1424e8300
// MovementHandlerArbiter::SetOutDataTracker   movementhandlerarbiter.cpp:477
namespace f4m_1424e8310 {
struct UnkObject {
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
    uint64_t unk70;
    void* unk78;
};

void MovementHandlerArbiter_SetOutDataTracker(UnkObject* self, void* value) {
    self->unk78 = value;
}
}   // namespace f4m_1424e8310

// @f4 0x1424e8310
// MovementHandlerArbiter::UpdateSmallDelta   movementhandlerarbiter.cpp:242
namespace f4m_1424e8320 {
struct MovementVector
{
	float data[8];
};

struct MovementHandlerUpdateDataSmallDelta
{
	char MovingSphereObstacles[0x40];
	char PolygonObstacles[0x40];
	MovementVector Translation;
	NiPoint3 Angle;
	bool bValidGoalData;
	float fPredictedGoalPathingDistance;
	float fPredictedGoalSpeedAtGoal;
	bool bPredictedGoalSoftGoalRadius;
	bool bValidActionData;
	float fDistanceUntilAction;
	float fRequestedSpeedAtAction;
	float fTimeDelta;
	float fMaxAcceleration;
	float fMaxDeceleration;
	NiPoint3 MaxRotationSpeed;
	float fAngleAcceleration;
};

struct MovementData
{
	NiPoint3 Rotation;
	float pad0c;
	NiPoint3 Translation;
	float pad1c;
	float fSpeed;
	float pad[3];
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
	float fTimeDelta;
	float pad34[3];
};

struct MovementHandlerAgentUpdateData
{
	MovementHandlerUpdateDataSmallDelta* pUpdateData;
	MovementHandlerOutputDataSmallDelta* pRetData;
};

class IMovementHandlerAgent
{
public:
	virtual ~IMovementHandlerAgent();
	virtual void Unk08();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateData& arData) = 0;
};

template <class Agent, class Data>
class IMovementAgentDataTracker
{
public:
	virtual ~IMovementAgentDataTracker();
	virtual void TrackData(Agent* apAgent, Data* apData) = 0;
};

class MovementArbiter
{
public:
	virtual ~MovementArbiter();
	char pad08[0x10];
};

class MovementHandlerArbiter : public MovementArbiter
{
public:
	struct StateData
	{
		float fSpeed;
		float fTranslationY;
		float fAngleZ;
		float fTimeDelta;
		float fOutSpeed;
		NiPoint3 OutTranslation;
		NiPoint3 OutRotation;
	};

	void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData);

	StateData State;
	unsigned int MyID;
	struct
	{
		IMovementHandlerAgent** data;
		uint32_t capacity;
		uint32_t pad;
		uint32_t size;
	} pAgentsA;
	void* pRegisterInterface;
	void* spDebugGeometry;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;
};

// src: PC_PDB_2019 0x1424e8320
void MovementHandlerArbiter::UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData)
{
	State.fSpeed = arUpdateData.Translation.data[4];
	State.fTranslationY = arUpdateData.Translation.data[2];
	State.fAngleZ = arUpdateData.Angle.z;
	State.fTimeDelta = arUpdateData.fTimeDelta;

	MovementHandlerAgentUpdateData agentUpdateData;
	agentUpdateData.pUpdateData = &arUpdateData;
	agentUpdateData.pRetData = &arRetData;

	for (uint32_t i = 0; i < pAgentsA.size; ++i)
	{
		pAgentsA.data[i]->UpdateSmallDelta(agentUpdateData);
		pInDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pUpdateData);
		pOutDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pRetData);
	}

	State.fOutSpeed = arRetData.fSpeed;
	State.OutTranslation.x = arRetData.Translation.x;
	State.OutTranslation.y = arRetData.Translation.y;
	State.OutTranslation.z = arRetData.Translation.z;
	State.OutRotation.x = arRetData.Rotation.x;
	State.OutRotation.y = arRetData.Rotation.y;
	State.OutRotation.z = arRetData.Rotation.z;
}
}   // namespace f4m_1424e8320

// @f4 0x1424e83f0
// MovementHandlerArbiter::UpdateLargeDelta   movementhandlerarbiter.cpp:285
namespace f4m_1424e8400 {
// Four floats copied one by one (a user copy constructor).
struct MovementVector4
{
    MovementVector4(const MovementVector4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    float x;
    float y;
    float z;
    float w;
};

// Hands the arbiter's movement value to each handler.
struct MovementHandlerVisitor
{
    const MovementVector4* value;
};

class MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Visit(MovementHandlerVisitor& visitor);
};

// src: RTTI (MovementHandlerArbiter vtable; this helper is the target of one of its slots)
class MovementHandlerArbiter
{
public:
    void SendToHandlers(const MovementVector4& value);

    void* vtable;                     // +0x00
    char m_pad[0x40];
    BSTArrayHeapAllocator handlers;   // +0x48 (MovementHandlerAgent* items)
    BSTArrayBase handlerCount;        // +0x58
};

// src: reasoned name. Copies the value, then passes it to every movement handler of the arbiter.
void MovementHandlerArbiter::SendToHandlers(const MovementVector4& value)
{
    MovementVector4 copy(value);
    MovementHandlerVisitor visitor;
    visitor.value = &copy;
    for (uint32_t i = 0; i < handlerCount.size; ++i)
    {
        static_cast<MovementHandlerAgent**>(handlers.data)[i]->Visit(visitor);
    }
}
}   // namespace f4m_1424e8400

// @f4 0x1424e8470
// MovementHandlerAgent::MovementHandlerAgent   movementhandlerarbiter.cpp:42
namespace f4m_1424e8480 {
extern unsigned char DAT_14302ed50[];
void MovementAgent_ctor(void* object);

struct MovementHandlerAgent
{
    virtual void unknown000() {}
    uint8_t unknown008[0x10];
    void* unknown018;

    MovementHandlerAgent() {}
};

MovementHandlerAgent* MovementHandlerAgent_ctor(MovementHandlerAgent* object)
{
    MovementAgent_ctor(object);
    object->MovementHandlerAgent::MovementHandlerAgent();
    object->unknown018 = DAT_14302ed50;
    return object;
}
}   // namespace f4m_1424e8480

// @f4 0x1424e84b0
// MovementHandlerAgent::~MovementHandlerAgent   movementhandlerarbiter.cpp:47
namespace f4m_1424e84c0 {
// IMovementHandlerAgent subobject of MovementHandlerAgent: only its vtable is touched here
struct MovementHandlerAgent_IMovementHandlerAgent {
    const void* const* vtable;
};

// MovementHandlerAgent: a MovementAgent (vtable at +0) implementing IMovementHandlerAgent (vtable at +0x18).  src: RTTI
struct MovementHandlerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementHandlerAgent_IMovementHandlerAgent iface;
};

// vtables of MovementHandlerAgent and of its IMovementHandlerAgent subobject (src: RTTI)
extern const void* const DAT_14302ecd8[];
extern const void* const DAT_14302ed50[];
// IMovementHandlerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementHandlerAgent_IMovementHandlerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementHandlerAgent* agent);

// src: RTTI: destructor of MovementHandlerAgent
void DestroyMovementHandlerAgent(MovementHandlerAgent* agent)
{
    agent->vtable = DAT_14302ecd8;
    agent->iface.vtable = DAT_14302ed50;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace f4m_1424e84c0

// @f4 0x1424e84f0
// MovementHandlerAgent::GetHandlerAgentType   movementhandlerarbiter.cpp:53
namespace f4m_1424e8500 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementHandlerAgent_GetHandlerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_1424e8500

// @f4 0x1424e8510
// MovementHandlerAgent::GetPipelineStageInterface   movementhandlerarbiter.cpp:61
namespace f4m_1424e8520 {
class MovementHandlerAgentAnimationDriven;

extern void* IMovementHandlerAgent_StageString;  // the interface id this handler answers to

// src: RTTI (slot 3 of the vtables of MovementHandlerAgentAnimationDriven and other movement handler agents); the
// function's name is not known. Returns the handler's interface at +0x18 when asked for the id IMovementHandlerAgent_StageString.
void* MovementHandlerAgent_GetPipelineStageInterface(MovementHandlerAgentAnimationDriven* object, void* const* id)
{
    if (*id == IMovementHandlerAgent_StageString && object) {
        return reinterpret_cast<char*>(object) + 0x18;
    }
    return 0;
}
}   // namespace f4m_1424e8520

// @f4 0x1424e8530
// `anonymous namespace'::FindAgentByType   movementhandlerarbiter.cpp:192
namespace f4m_1424e8540 {
// Interned engine string (BSFixedString: one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

// Object that reports its name through slot 1.
class NamedObject
{
public:
    virtual ~NamedObject();
    virtual const FixedString* GetName();
};

// True when the object exists and carries the given name.
bool FindAgentByType_f(NamedObject* object, const FixedString* name)
{
    if (object)
        return *object->GetName() == *name;
    return false;
}
}   // namespace f4m_1424e8540

// @f4 0x1424e86d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementArbiter> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFi   bstscattertable.h:438
namespace f4m_1424e86e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1424e86e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1424e86e0* m_next;     // 10

	ScatterEntry_1424e86e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1424e86e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1424e86e0* a_entry, ScatterEntry_1424e86e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1424e86e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1424e86e0* m_eolPtr;   // 10

	ScatterEntry_1424e86e0* BSTScatterTableKernel_GetNewEntry(ScatterEntry_1424e86e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1424e86e0* Find(ScatterEntry_1424e86e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1424e86e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_1424e86e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1424e86e0::BSTScatterTableKernel_SetAt(ScatterEntry_1424e86e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1424e86e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1424e86e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1424e86e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1424e86e0* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1424e86e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1424e86e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1424e86e0), entry, sizeof(ScatterEntry_1424e86e0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1424e86e0

// @f4 0x1424e8840
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<MovementArbiter> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixe   bstscattertable.h:1058
namespace f4m_1424e8850 {
extern "C" {
void BSCRC32_GenerateCRC(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash(void* self);
}

struct EntryOwner_1424e8850
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1424e8850(EntryOwner_1424e8850* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1424e8850

// @f4 0x1424e8980
// AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>   movementarbiter.h:157
namespace f4m_1424e8990 {
class MovementArbiter
{
};

class MovementHandlerArbiter
{
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32> ArbiterFactories_1424e8990;

ArbiterFactories_1424e8990* BSTSingletonImplicit_QInstance_3() throw();
void BSTScatterTableBase_SetAtImpl(void* factories, const BSFixedString& key, void* const& factory) throw();
void MovementArbiter_RegisterSaveType(bool flag, const BSFixedString& key) throw();

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& key)
    {
        BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance_3()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T>
class AutoRegisterMovementArbiterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, MovementArbiter>, ArbiterFactories_1424e8990>
{
public:
    AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementArbiterCreator();
};

template <>
AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, ArbiterFactories_1424e8990>(key)
{
    MovementArbiter_RegisterSaveType(flag, key);
}
}   // namespace f4m_1424e8990

// @f4 0x1424e8d60
// AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::`scalar deleting destructor'
namespace f4m_1424e8d70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e8d70

// @f4 0x1424e8ea0
// IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta>::`scalar deleting destructor'
namespace f4m_1424e8eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302ee28[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* IMovementAgentDataTracker_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_14302ee28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424e8eb0

// @f4 0x1424e8f40
// MovementAgentNullTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta>::`scalar deleting destructor'
namespace f4m_1424e8f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302ee28[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_14302ee28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424e8f50

// @f4 0x1424e8f90
// IMovementHandlerAgent::`scalar deleting destructor'
namespace f4m_1424e8fa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPipelineStageInterface_dtor(void*, int);

void* IMovementHandlerAgent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IPipelineStageInterface_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424e8fa0

// @f4 0x1424e8ff0
// MovementHandlerAgent::`scalar deleting destructor'
namespace f4m_1424e9000 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgent (src: RTTI)
struct MovementHandlerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgent@@6B@
extern const void* const DAT_14302ecd8[];
// src: RTTI vtable ??_7MovementHandlerAgent@@6BIMovementHandlerAgent@@@
extern const void* const DAT_14302ed50[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgent vtable)
MovementHandlerAgent* MovementHandlerAgent_ScalarDeletingDestructor(MovementHandlerAgent* object, uint32_t flags)
{
    object->vtable = DAT_14302ecd8;
    object->vtableIMovementHandlerAgent = DAT_14302ed50;
    IPipelineStageInterface_dtor(&object->vtableIMovementHandlerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424e9000

// @f4 0x1424e9070
// MovementHandlerArbiter::`scalar deleting destructor'
namespace f4m_1424e9080 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerArbiter_dtor(void*, int);

void* MovementHandlerArbiter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementHandlerArbiter_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424e9080

// @f4 0x1424e9440
// BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta> >::QInstance   bstsingleton.h:412
namespace f4m_1424e9450 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_146594644;
extern uint32_t DAT_146594650;
extern StaticObject DAT_146594648;
extern char DAT_14302ee40;
extern void QInstance_10_destroy_instance_2();

void atexit_f(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance()
{
    int state = BeginInit(&DAT_146594644);
    if ((DAT_146594650 & 1) == 0) {
        DAT_146594650 |= 1;
        DAT_146594648.vtable = &DAT_14302ee40;
        atexit_f(QInstance_10_destroy_instance_2);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_146594644 = 2;
    }
    return &DAT_146594648;
}










}   // namespace f4m_1424e9450

// @f4 0x1424e9a00
// MovementAgentNullTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta>::TrackAgentData   movementagentdatatracker.h:73
namespace f4m_1424e9a10 {
struct IMovementHandlerAgent;
struct MovementHandlerUpdateDataSmallDelta;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_2(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>*)
{
}
}   // namespace f4m_1424e9a10

// @f4 0x142b39580
// `dynamic initializer for 'IMovementHandlerAgent::StageString''   movementhandlerarbiter.cpp:67
namespace f4m_142b39590 {
class BSFixedString;

extern BSFixedString IMovementHandlerAgent_StageString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StageString();
extern int atexit_f(void (*cleanup)());

void init_StageString()
{
    BSFixedString_ctor(&IMovementHandlerAgent_StageString, "Handler Stage");
    atexit_f(destroy_StageString);
}
}   // namespace f4m_142b39590

// @f4 0x142b39610
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerArbiter''   movementhandlerarbiter.cpp:73
namespace f4m_142b39620 {
struct InternedName
{
    const char* text;
};

struct MovementArbiterCreator
{
    const void* const* dispatch;
};

struct MovementFactoryEntry
{
    InternedName name;
    MovementArbiterCreator* creator;
    MovementFactoryEntry* next;
};

struct MovementFactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    MovementFactoryEntry* chainEnd;
    MovementFactoryEntry inlineEntries[32];
    MovementFactoryEntry* buckets;
};

struct MovementFactoryManager
{
    void* dispatch;
    MovementFactoryTable table;
};

extern uint32_t DAT_146594640;
extern InternedName typeString_f;
extern MovementArbiterCreator DAT_146594630;
extern const void* DAT_14302edc8[];
extern const void* DAT_14302ee08[];

void BSFixedString_ctor(InternedName* name, const char* text);
void QClassArbiterType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerArbiter();
void atexit_f(void (*cleanup)());
MovementFactoryManager* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(MovementFactoryTable* table, MovementFactoryEntry* buckets, uint32_t hash,
                   const InternedName* name, MovementArbiterCreator* const* creator, bool* inserted);
void BSTScatterTableBase_Rehash(MovementFactoryTable* table);
void MovementArbiter_RegisterSaveType(bool clear, const InternedName* name);

inline bool InsertCreator(MovementFactoryTable* table, uint32_t hash, MovementArbiterCreator* const* creator,
                          bool* inserted)
{
    return BSTScatterTableKernel_SetAt(table, table->buckets, hash, &typeString_f, creator, inserted);
}

__forceinline void RegisterCreator(MovementArbiterCreator* creator)
{
    MovementFactoryTable* table = &BSTSingletonImplicit_QInstance_3()->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, typeString_f.text, 0);
    const uint32_t nameHash = hash;
    bool inserted;
    if (!InsertCreator(table, nameHash, &creator, &inserted))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!InsertCreator(table, nameHash, &creator, &inserted));
    }
}

void init_autoRegisterMovementHandlerArbiter()
{
    if (!(DAT_146594640 & 1))
    {
        DAT_146594640 |= 1;
        BSFixedString_ctor(&typeString_f, "Handler Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }

    DAT_146594630.dispatch = DAT_14302edc8;
    RegisterCreator(&DAT_146594630);

    DAT_146594630.dispatch = DAT_14302ee08;
    MovementArbiter_RegisterSaveType(false, &typeString_f);
    return atexit_f(destroy_autoRegisterMovementHandlerArbiter);
}
}   // namespace f4m_142b39620

// @f4 0x142b39730
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b39740 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b39740

// @f4 0x142b39750
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b39760 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b39760

// @f4 0x142b39770
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b39780 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b39780

// @f4 0x142c02290
// `dynamic atexit destructor for 'IMovementHandlerAgent::StageString''
namespace f4m_142c022a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementHandlerAgent_StageString;
void BSFixedString_dtor(void *object);

void destroy_StageString() { BSFixedString_dtor(&IMovementHandlerAgent_StageString); }
}   // namespace f4m_142c022a0

// @f4 0x142c022a0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerArbiter''
namespace f4m_142c022b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594630;

void destroy_autoRegisterMovementHandlerArbiter()
{
    DAT_146594630 = &DAT_14302ed88;
}
}   // namespace f4m_142c022b0

// @f4 0x142c022c0
// `BSTSingletonImplicit<MovementAgentNullTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142c022d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ee28;
extern void* DAT_146594648;

void QInstance_10_destroy_instance_4()
{
    DAT_146594648 = &DAT_14302ee28;
}
}   // namespace f4m_142c022d0

// @f4 0x142c022d0
// `MovementHandlerArbiter::QClassArbiterType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c022e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassArbiterType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c022e0
