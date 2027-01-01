#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x142534ab0
// MovementMessageDoor::~MovementMessageDoor   movementmessageactivatedoor.cpp:53
namespace f4m_142534ac0 {
extern "C" void* DAT_143032ba8;
extern "C" void MovementMessage_dtor(void* self);

struct RefObj_142534ac0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_142534ac0 {
    void* vtable;
    uint64_t unk08;
    RefObj_142534ac0* refObj;
};

extern "C" void MovementMessageDoor_dtor(Cls_142534ac0* self)
{
    self->vtable = &DAT_143032ba8;
    RefObj_142534ac0* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    MovementMessage_dtor(self);
}
}   // namespace f4m_142534ac0

// @f4 0x142534af0
// MovementMessageDoor::Write   movementmessageactivatedoor.cpp:60
namespace f4m_142534b00 {
struct Cls_142534b00 {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void MovementMessageDoor_Write(Cls_142534b00* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    bool flag = self->unk10 != nullptr;
    reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x50 / 8])(arg, static_cast<uint8_t>(flag));
    if (flag) {
        void* p = self->unk10;
        if (p != nullptr) {
            void** pvtbl = *reinterpret_cast<void***>(p);
            int r = reinterpret_cast<int(*)(void*)>(pvtbl[1])(p);
            void** avtbl = *reinterpret_cast<void***>(arg);
            reinterpret_cast<void(*)(void*, int)>(avtbl[0x20 / 8])(arg, r);
            void* q = self->unk10;
            void** qvtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*, void*)>(qvtbl[0x18 / 8])(q, arg);
        } else {
            void** avtbl = *reinterpret_cast<void***>(arg);
            reinterpret_cast<void(*)(void*, int)>(avtbl[0x20 / 8])(arg, 0);
        }
    }
}
}   // namespace f4m_142534b00

// @f4 0x142534b80
// MovementMessageDoor::Read   movementmessageactivatedoor.cpp:74
namespace f4m_142534b90 {
// The second argument's type is a stand-in whose virtual method at vtable slot 10
// (offset 0x50) reports a flag through its out parameter.
struct DoorMessage {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void queryFlag(bool* out) {}
};

struct DoorState {
    void* unk00;
    void* unk08;
    int unk10;
};

void BSTPathingFactoryManager_Read(DoorMessage* msg, int* state);

void MovementMessageDoor_Read(DoorState* state, DoorMessage* msg) {
    bool flag;
    msg->queryFlag(&flag);
    if (flag) {
        BSTPathingFactoryManager_Read(msg, &state->unk10);
    }
}
}   // namespace f4m_142534b90

// @f4 0x142534bd0
// MovementMessageDoor::FixupNumericID   movementmessageactivatedoor.cpp:88
namespace f4m_142534be0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x28
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void MovementMessageDoor_FixupNumericID(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::MovementMessageDoor_FixupNumericID(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_142534be0

// @f4 0x142534bf0
// MovementMessageDoor::MovementMessageDoor   movementmessageactivatedoor.cpp:37
namespace f4m_142534c00 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessageDoor : RC { virtual ~MovementMessageDoor(); W<void*> m10; MovementMessageDoor(); };
// src: RTTI
MovementMessageDoor::MovementMessageDoor() : m10(0) {}
}   // namespace f4m_142534c00

// @f4 0x142534c10
// MovementMessageDoor::MovementMessageDoor   movementmessageactivatedoor.cpp:46
namespace f4m_142534c20 {
struct RefObj8 { void* vt; volatile long refCount; };
struct DoorPtr { RefObj8* p; DoorPtr(const DoorPtr& o) : p(o.p) { if (o.p) _InterlockedIncrement(&o.p->refCount); } };
class MovementMessage { public: MovementMessage() : refCount(0) {} virtual ~MovementMessage(); uint32_t refCount; };
class MovementMessageDoor : public MovementMessage { public: MovementMessageDoor(const DoorPtr& d); virtual ~MovementMessageDoor(); DoorPtr door; };
MovementMessageDoor::MovementMessageDoor(const DoorPtr& d) : door(d) {}
}   // namespace f4m_142534c20

// @f4 0x142534c40
// MovementMessageApproachingDoor::MovementMessageApproachingDoor   movementmessageactivatedoor.cpp:99
namespace f4m_142534c50 {
// MovementMessageApproachingDoor_ctor: MovementMessageApproachingDoor constructor: clears the message fields and
// installs the vtable.

class MovementMessageApproachingDoor
{
public:
    virtual ~MovementMessageApproachingDoor() {}

    MovementMessageApproachingDoor* MovementMessageApproachingDoor_ctor();

    unsigned int type;
    void* door;
};

MovementMessageApproachingDoor* MovementMessageApproachingDoor::MovementMessageApproachingDoor_ctor()
{
    type = 0;
    door = 0;
    this->MovementMessageApproachingDoor::~MovementMessageApproachingDoor();
    return this;
}
}   // namespace f4m_142534c50

// @f4 0x142534c60
// MovementMessageApproachingDoor::MovementMessageApproachingDoor   movementmessageactivatedoor.cpp:107
namespace f4m_142534c70 {
extern uint8_t DAT_143032ba8[];
extern uint8_t DAT_143032be8[];

uint64_t * MovementMessageApproachingDoor_ctor_2(uint64_t *argument1,int64_t *argument2)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143032ba8;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143032be8;
  return argument1;
}
}   // namespace f4m_142534c70

// @f4 0x142534ca0
// MovementMessageApproachingDoor::~MovementMessageApproachingDoor   movementmessageactivatedoor.cpp:113
namespace f4m_142534cb0 {
extern "C" void* DAT_143032ba8;
extern "C" void MovementMessage_dtor(void* self);

struct RefObj_142534ac0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_142534ac0 {
    void* vtable;
    uint64_t unk08;
    RefObj_142534ac0* refObj;
};

extern "C" void MovementMessageApproachingDoor_dtor(Cls_142534ac0* self)
{
    self->vtable = &DAT_143032ba8;
    RefObj_142534ac0* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    MovementMessage_dtor(self);
}
}   // namespace f4m_142534cb0

// @f4 0x142534ce0
// MovementMessageApproachingDoor::GetType   movementmessageactivatedoor.cpp:120
namespace f4m_142534cf0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageApproachingDoor_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageApproachingDoor", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142534cf0

// @f4 0x142534d20
// MovementMessageApproachingDoor::GetClassType   movementmessageactivatedoor.cpp:128
namespace f4m_142534d30 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageApproachingDoor_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageApproachingDoor", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142534d30

// @f4 0x142534d90
// MovementMessageActivateDoor::MovementMessageActivateDoor   movementmessageactivatedoor.cpp:149
namespace f4m_142534da0 {
extern uint8_t DAT_143032ba8[];
extern uint8_t DAT_143032c28[];
extern uint8_t DAT_143032c68[];

uint64_t * MovementMessageActivateDoor_ctor(uint64_t *argument1,int64_t *argument2)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143032ba8;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143032c28;
  argument1[3] = (uint64_t)DAT_143032c68;
  return argument1;
}
}   // namespace f4m_142534da0

// @f4 0x142534de0
// MovementMessageActivateDoor::~MovementMessageActivateDoor   movementmessageactivatedoor.cpp:155
namespace f4m_142534df0 {
extern "C" void* DAT_143032c28;
extern "C" void* DAT_143032c68;
extern "C" void* DAT_143032ba8;
extern "C" void IPathFollowerAction_dtor(void* self);
extern "C" void MovementMessage_dtor(void* self);

struct RefObj_142534df0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_142534df0 {
    void* vtable;
    uint64_t unk08;
    RefObj_142534df0* refObj;
    void* vtable18;
};

extern "C" void MovementMessageActivateDoor_dtor(Cls_142534df0* self)
{
    self->vtable = &DAT_143032c28;
    self->vtable18 = &DAT_143032c68;
    IPathFollowerAction_dtor(reinterpret_cast<uint8_t*>(self) + 0x18);
    RefObj_142534df0* ref = self->refObj;
    self->vtable = &DAT_143032ba8;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(__fastcall*)(RefObj_142534df0*, int)>(vt[0])(ref, 1);
        }
    }
    MovementMessage_dtor(self);
}
}   // namespace f4m_142534df0

// @f4 0x142534e40
// MovementMessageActivateDoor::GetType   movementmessageactivatedoor.cpp:162
namespace f4m_142534e50 {
extern int icrc_2;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageActivateDoor_GetType()
{
    if (icrc_2 == 0)
    {
        BSCRC32_GenerateCRC(&icrc_2, "MovementMessageActivateDoor", 0, 0);
    }
    return icrc_2;
}
}   // namespace f4m_142534e50

// @f4 0x142534e80
// MovementMessageActivateDoor::GetClassType   movementmessageactivatedoor.cpp:170
namespace f4m_142534e90 {
extern int icrc_2;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageActivateDoor_GetClassType()
{
    if (icrc_2 == 0)
    {
        BSCRC32_GenerateCRC(&icrc_2, "MovementMessageActivateDoor", 0, 0);
    }
    return icrc_2;
}
}   // namespace f4m_142534e90

// @f4 0x142534ec0
// MovementMessageActivateDoor::GetPathFollowerActionInterface   movementmessageactivatedoor.cpp:180
namespace f4m_142534ed0 {
struct Obj {
    char m_pad[1];
};
Obj* MovementMessageActivateDoor_GetPathFollowerActionInterface(Obj* self) { return self ? (Obj*)((char*)self + 0x18) : 0; }
}   // namespace f4m_142534ed0

// @f4 0x142534ee0
// MovementMessageActivateDoor::Init   movementmessageactivatedoor.cpp:191
namespace f4m_142534ef0 {
// src: PC_PDB_2019 0x142534ef0

// The parameters the path follower hands to the door action each update: where
// it is, the path it walks and how far along that path it has come.
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const float DAT_142c48d60;

class NiPoint3A
{
public:
	float x;
	float y;
	float z;
	float pad;
};

class BSPathingSolution
{
public:
	bool FindPointOnPath(float afParameter, float afDistance, bool abFromStart,
	                     float& arfParameter, NiPoint3A& arPoint, float afTime) const;
};

class BSPathingRequest;

template <class T>
class BSTSmartPointer
{
public:
	operator T*() const
	{
		return m_pObject;
	}

	T* operator->() const
	{
		return m_pObject;
	}

	T* m_pObject;   // +0x0
};

struct PathFollowerStateUpdateData
{
	NiPoint3A CurrentLocation;                              // +0x00
	NiPoint3A CurrentEuler;                                 // +0x10
	BSTSmartPointer<BSPathingRequest> spRequest;            // +0x20
	BSTSmartPointer<BSPathingSolution> spPath;              // +0x28
	const void* rMovementState;                             // +0x30
	void* pRegisterInterface;                               // +0x38
	const NiPoint3A* rCurrentPointOnPath;                   // +0x40
	const float fCurrentParameter;                          // +0x48
	const float fDistanceToGoal;                            // +0x4c
	const float fTimeDelta;                                 // +0x50
};

// The moving thing the door watches: the speed it reports decides whether the
// action is worth running this frame.
class IMovementSpeedSource
{
public:
	virtual void Unk_00();
	virtual void Unk_08();
	virtual void Unk_10();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void Unk_28();
	virtual void Unk_30();
	virtual void Unk_38();
	virtual void Unk_40();
	virtual void Unk_48();
	virtual void Unk_50();
	virtual void Unk_58();
	virtual void Unk_60();
	virtual void Unk_68();
	virtual float GetSpeed();
};

// The door the message was sent for: the message part first, the path follower
// action it answers through 0x18 bytes in.
class MovementMessageDoor
{
public:
	virtual void Unk_00();

	void* m_pUnk08;                         // +0x08
	IMovementSpeedSource* m_pMover;         // +0x10
};

class IPathFollowerAction
{
public:
	virtual bool Init(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                  float& arfOutPrepareParameter);
	virtual bool Prepare(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                     float& arfOutPrepareParameter);
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
	virtual bool Init(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                  float& arfOutPrepareParameter);
};

bool MovementMessageActivateDoor::Init(const PathFollowerStateUpdateData& arUpdateData,
                                       float afNodeParameter, float& arfOutPrepareParameter)
{
	float fSpeed = 0.0f;
	if (m_pMover)
		fSpeed = m_pMover->GetSpeed();

	bool bMoving = fSpeed > 0.0f;
	if (bMoving)
	{
		NiPoint3A kPoint;
		kPoint.x = NiPoint3_ZERO;
		kPoint.y = DAT_145c08da4;
		kPoint.z = DAT_145c08da8;
		arUpdateData.spPath->FindPointOnPath(afNodeParameter, fSpeed, false,
		                                     arfOutPrepareParameter, kPoint, DAT_142c48d60);
		if (arUpdateData.fCurrentParameter > arfOutPrepareParameter)
			arfOutPrepareParameter = arUpdateData.fCurrentParameter;
	}
	return bMoving;
}
}   // namespace f4m_142534ef0

// @f4 0x142534fc0
// MovementMessageActivateDoor::Prepare   movementmessageactivatedoor.cpp:219
namespace f4m_142534fd0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t IMovementMessageInterface_TypeString;

extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void* MemoryManager_Allocate(uint64_t* heap, uint64_t size, uint32_t alignment, bool aligned);
extern "C" float IMovementState_DenormalizeSpeed(void* target, float value);

struct Task_142534fd0 {
    virtual void Release(int flags) = 0;
    long refCount;                          
};

struct SourceObject_142534fd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual float unk70() = 0;
};

struct Slot_142534fd0 {
    SourceObject_142534fd0* source;         
};

struct FoundObject_142534fd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(Task_142534fd0** task) = 0;
};

struct Finder_142534fd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual FoundObject_142534fd0* unk18(void* filter) = 0;
};

struct FloatSource_142534fd0 {
    virtual void unk00() = 0;
    virtual float unk08() = 0;
};

struct Provider_142534fd0 {
    uint8_t unk00[0x100];                   
    FloatSource_142534fd0* source;          
};

struct Context_142534fd0 {
    uint8_t unk00[0x20];                    
    Provider_142534fd0* provider;           
    uint8_t unk28[0x08];                    
    void* callbackTarget;                   
    Finder_142534fd0* finder;               
};

extern "C" Task_142534fd0* MovementMessageApproachingDoor_ctor_2(void* memory, Slot_142534fd0* owner);

bool MovementMessageActivateDoor_Prepare(Slot_142534fd0* slot, Context_142534fd0* context, float* out)
{
    Slot_142534fd0* owner = slot - 1;
    SourceObject_142534fd0* source = owner->source;
    if (source)
    {
        if (source->unk70() > 0.0f)
        {
            Finder_142534fd0* finder = context->finder;
            if (finder)
            {
                FoundObject_142534fd0* found = finder->unk18(&IMovementMessageInterface_TypeString);
                if (found)
                {
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
                    Task_142534fd0* task;
                    if (memory)
                    {
                        task = MovementMessageApproachingDoor_ctor_2(memory, owner);
                        if (task)
                            _InterlockedIncrement(&task->refCount);
                    }
                    else
                        task = 0;
                    Task_142534fd0* local = task;
                    if (local)
                        _InterlockedIncrement(&local->refCount);
                    found->unk10(&local);
                    if (local)
                    {
                        Task_142534fd0* dying = local;
                        if (_InterlockedDecrement(&dying->refCount) == 0)
                            dying->Release(1);
                    }
                    if (task && _InterlockedDecrement(&task->refCount) == 0)
                        task->Release(1);
                }
            }
        }
        else
        {
            *out = 0.0f;
            return true;
        }
        float value = context->provider->source->unk08();
        *out = IMovementState_DenormalizeSpeed(context->callbackTarget, value);
        return true;
    }
    *out = 0.0f;
    return true;
}
}   // namespace f4m_142534fd0

// @f4 0x142535130
// MovementMessageActivateDoor::Execute   movementmessageactivatedoor.cpp:261
namespace f4m_142535140 {
// src: REASONED copies the selected field to the output and reports success.
bool CopyDwordAt48ToOutput0(const void*, const uint32_t* fields, uint32_t* output) {
    output[0] = fields[18];
    return true;
}
}   // namespace f4m_142535140

// @f4 0x142535140
// BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount><MovementMessageApproachingDoor>   bstsmartpointer.h:152
namespace f4m_142535150 {
struct Counted_142535150 {
    void* vtable;
    volatile long refCount;
};

// Copies a reference-counted pointer into the target and adds a reference to the object it points to; returns the target.
Counted_142535150** BSTSmartPointer_ctor(Counted_142535150** target, Counted_142535150* const* source)
{
    *target = *source;
    if (*source) {
        _InterlockedIncrement(&(*source)->refCount);
    }
    return target;
}
}   // namespace f4m_142535150

// @f4 0x142535160
// AutoRegisterCreator<MovementMessageActivateDoor,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageActivateDoor,BSTSmartPointerPathingFactoryManager<Movemen   bstcreatefactory.h:124
namespace f4m_142535170 {
class MovementMessage;
class MovementMessageActivateDoor;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The key-to-creator map; its layout is not known yet.
struct CreatorMap_142535170
{
    uint64_t unk00;
};

// src: RTTI
template <class Base, uint32_t Size>
class BSTSmartPointerPathingFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_142535170 creators; // 0x08
};

typedef BSTSmartPointerPathingFactoryManager<MovementMessage, 64> MessageFactory_142535170;

MessageFactory_142535170* BSTSingletonImplicit_QInstance(); // the movement message factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given key.
    AutoRegisterFactory(const BSFixedString& key)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->creators, key, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, MessageFactory_142535170> DoorRegisterFactory_142535170;

void BSTScatterTableBase_SetAtImpl(CreatorMap_142535170* creators, const BSFixedString& key, DoorRegisterFactory_142535170** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public DoorRegisterFactory_142535170
{
public:
    AutoRegisterCreator(const BSFixedString& key);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the activate-door message creator.
template <>
AutoRegisterCreator<MovementMessageActivateDoor, MessageFactory_142535170>::AutoRegisterCreator(const BSFixedString& key) :
    DoorRegisterFactory_142535170(key)
{
}
}   // namespace f4m_142535170

// @f4 0x1425351b0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageActi   bstfactory.h:205
namespace f4m_1425351c0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActivateDoor;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1425351c0

// @f4 0x142535200
// AutoRegisterPathing<MovementMessageActivateDoor,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageActivateDoor,BSTSmartPointerPathingFactoryManager<Movemen   bstpathingfactory.h:116
namespace f4m_142535210 {
extern const uint8_t DAT_143032cb0;
extern const uint8_t DAT_143032cf0;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032cb0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_143032cf0;
    return factory;
}
}   // namespace f4m_142535210

// @f4 0x142535370
// AutoRegisterCreator<MovementMessageActivateDoor,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142535380 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535380

// @f4 0x1425353c0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1425353d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425353d0

// @f4 0x142535410
// AutoRegisterPathing<MovementMessageActivateDoor,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142535420 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535420

// @f4 0x142535460
// BSTDerivedCreator<MovementMessageActivateDoor,MovementMessage>::`scalar deleting destructor'
namespace f4m_142535470 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d484d8[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct ActivateDoorMessageCreator
{
    const void* dispatch;

    ActivateDoorMessageCreator* BSTDerivedCreator_scalar_deleting_destructor(uint32_t deleteFlags);
};

ActivateDoorMessageCreator* ActivateDoorMessageCreator::BSTDerivedCreator_scalar_deleting_destructor(uint32_t deleteFlags)
{
    dispatch = DAT_142d484d8;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142535470

// @f4 0x1425354b0
// MovementMessageActivateDoor::`scalar deleting destructor'
namespace f4m_1425354c0 {
extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;
extern void* DAT_143032c28[];extern void* DAT_143032c68[];extern void* DAT_143032ba8[];
struct Ref{virtual void DeleteThis(unsigned);long count;};
struct Part{void* vtable;void IPathFollowerAction_dtor();};
struct Object{void* vtable;void* field08;Ref* ref;Part part;void MovementMessage_dtor();Object* MovementMessageActivateDoor_scalar_deleting_destructor(unsigned);};
Object* Object::MovementMessageActivateDoor_scalar_deleting_destructor(unsigned flags){vtable=DAT_143032c28;part.vtable=DAT_143032c68;part.IPathFollowerAction_dtor();Ref* p=ref;vtable=DAT_143032ba8;if(p && !_InterlockedDecrement(&p->count))p->DeleteThis(1);MovementMessage_dtor();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace f4m_1425354c0

// @f4 0x142535550
// MovementMessageApproachingDoor::`scalar deleting destructor'
namespace f4m_142535560 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143032ba8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* MovementMessage_dtor(void*);

void* MovementMessageApproachingDoor_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143032ba8;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    MovementMessage_dtor(apArg1);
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
}   // namespace f4m_142535560

// @f4 0x1425355d0
// MovementMessageDoor::`scalar deleting destructor'
namespace f4m_1425355e0 {
extern "C" void MovementMessage_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// The movement message vtable.
// src: RTTI (?7MovementMessageDoor)
extern "C" void* DAT_143032ba8[];
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// A reference counted object whose DeleteThis is the first virtual.
// src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    volatile long refCount;                   // +0x08
};

// The movement message door object.
// src: reasoned name
struct MovementMessageDoor {
    void* vtable;            // +0x00
    char pad8[8];
    RefCounted* payload;     // +0x10
};

// Destroys the door message, releasing its payload and freeing the memory.
// src: reasoned name
void* DeleteMovementMessageDoor(MovementMessageDoor* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = DAT_143032ba8;
    RefCounted* payload = self->payload;
    if (payload != NULL) {
        if (_InterlockedDecrement(&payload->refCount) == 0)
            payload->DeleteThis(1);
    }
    MovementMessage_dtor(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1425355e0

// @f4 0x142535660
// BSTDerivedCreator<MovementMessageActivateDoor,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142535670 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Header_142535670
{
    Header_142535670() throw() : unk08(0) {}
    uint32_t unk08;
};

struct Tail_142535670
{
    Tail_142535670() throw() : unk10(0) {}
    uint64_t unk10;
};

class __declspec(novtable) MovementMessage : public Header_142535670
{
public:
    virtual void v0() {}
};

class __declspec(novtable) MovementMessageDoor : public MovementMessage
{
public:
    MovementMessageDoor() throw() : unk10(0) {}
    virtual void v1() {}
    uint64_t unk10;
};

class __declspec(novtable) IPathFollowerAction
{
public:
    virtual void a0() {}
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
    MovementMessageActivateDoor() throw() {}
    virtual void v0() {}
    virtual void v1() {}
    virtual void a0() {}
};

class Creator_142535670
{
public:
    MovementMessage* BSTDerivedCreator_Create();
};

MovementMessage* Creator_142535670::BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
    MovementMessageActivateDoor* object = memory ? new (memory) MovementMessageActivateDoor() : 0;
    return object;
}
}   // namespace f4m_142535670

// @f4 0x1425356d0
// BSTDerivedCreator<MovementMessageActivateDoor,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425356e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425356e0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x1425356f0
// BSTSmartPointerIntrusiveRefCount<MovementMessageApproachingDoor>::Release   bstsmartpointer.h:428
namespace f4m_142535700 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142535700

// @f4 0x142b3c3b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3c3c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3c3c0

// @f4 0x142b3c3d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3c3e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3c3e0

// @f4 0x142b3c3f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageActivateDoor''   movementmessageactivatedoor.cpp:29
namespace f4m_142b3c400 {
extern int icrc_2;
extern unsigned char DAT_146594a60[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageActivateDoor();

void init_autoRegisterMovementMessageActivateDoor()
{
    if (icrc_2 == 0)
    {
        BSCRC32_GenerateCRC(&icrc_2, "MovementMessageActivateDoor", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a60, icrc_2);
    atexit_f(destroy_autoRegisterMovementMessageActivateDoor);
}
}   // namespace f4m_142b3c400

// @f4 0x142b3c440
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3c450 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3c450

// @f4 0x142b3c460
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3c470 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3c470

// @f4 0x142b3c480
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3c490 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3c490

// @f4 0x142c03150
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageActivateDoor''
namespace f4m_142c03160 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a60;

void destroy_autoRegisterMovementMessageActivateDoor()
{
    DAT_146594a60 = &DAT_142d484d8;
}
}   // namespace f4m_142c03160
