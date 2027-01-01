#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142502530
// MovementAgentActorState::MovementAgentActorState   movementagentactorstate.cpp:55
namespace f4m_142502540 {
struct Object;
struct Object2;
struct Object3;

struct Object3
{
    void* volatile m0;
};

struct Object
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    void* m20;
    void* m28;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    int m44;
    __int64 m48;
    void* m50;
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    unsigned char m68;
    uint8_t pad69[0x7];
    int m70;

    void* MovementAgentActorState_ctor();
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    float m10;
    float m14;
    float m18;
    int m1c;
    int m20;
    int m24;
    int m28;
};

extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern float DefaultRotationSpeedMultS;
extern float DAT_1438a5d9c;
extern float DAT_1438a5da0;
extern int DAT_1438cce00;
extern unsigned char DAT_142c4ad08[];
extern unsigned char DAT_1430302b8[];
extern unsigned char DAT_143030330[];
extern unsigned char DAT_143030358[];
extern unsigned char DAT_143030378[];
extern unsigned char DAT_1438cc980[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* BSReadWriteLock_ctor(void*);
void* MovementPlannerAgent_ctor(void*);

void* Object::MovementAgentActorState_ctor()
{
    Object* apArg1 = this;
    MovementPlannerAgent_ctor(apArg1);
    apArg1->m0 = DAT_1430302b8;
    apArg1->m18 = DAT_143030330;
    apArg1->m20 = DAT_143030358;
    apArg1->m28 = DAT_143030378;
    (&apArg1->m30)[0] = 0;
    apArg1->m34 = NiPoint3_INFINITY_POINT3;
    apArg1->m38 = DAT_1438487e4;
    (&apArg1->m3c)[0] = DAT_1438487e8;
    apArg1->m40 = 0;
    apArg1->m44 = 0x7f7fffff;
    apArg1->m48 = 0x7f7fffff;
    apArg1->m50 = 0;
    apArg1->m58 = 1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object2* result3 = (Object2*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x30, 0, 0));
    Object2* value4;
    if (result3 != 0)
    {
        result3->m8 = 0;
        result3->m0 = DAT_142c4ad08;
        result3->m10 = DefaultRotationSpeedMultS;
        result3->m14 = DAT_1438a5d9c;
        (&result3->m18)[0] = DAT_1438a5da0;
        result3->m1c = 0;
        result3->m20 = 0x3f800000;
        result3->m24 = 0x3f800000;
        result3->m28 = 0x3f800000;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apArg1->m60 = value4;
    if (value4 != 0)
    {
        _InterlockedIncrement((long*)&value4->m8);
    }
    (void)*BSReadWriteLock_ctor(&apArg1->m68);
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace f4m_142502540

// @f4 0x142502670
// MovementAgentActorState::~MovementAgentActorState   movementagentactorstate.cpp:60
namespace f4m_142502680 {
extern "C" void IMovementInterface_dtor(void* self);
extern "C" void MovementPlannerAgent_dtor(void* self);
extern "C" void* IMovementSetState_TypeString;
extern "C" void* IMovementQueryState_TypeString;
extern "C" void* DAT_1430302b8;
extern "C" void* DAT_143030330;
extern "C" void* DAT_143030358;
extern "C" void* DAT_143030378;
extern "C" void* DAT_142d485b0;
extern "C" void* DAT_143030290;

struct Cls_142502680 {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    uint8_t unk30[0x20];
    void* unk50;
    uint8_t unk58[8];
    void* unk60;
};

struct RefCounted_142502680 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void MovementAgentActorState_dtor(Cls_142502680* self)
{
    self->vtbl00 = &DAT_1430302b8;
    self->vtbl18 = &DAT_143030330;
    self->vtbl20 = &DAT_143030358;
    self->vtbl28 = &DAT_143030378;

    void* p50 = self->unk50;
    if (p50 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p50);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p50, &IMovementSetState_TypeString);
        void* p50b = self->unk50;
        void** vtbl2 = *reinterpret_cast<void***>(p50b);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[4])(p50b, &IMovementQueryState_TypeString);
        self->unk50 = nullptr;
    }

    void* p60 = self->unk60;
    if (p60 != nullptr) {
        RefCounted_142502680* rc = reinterpret_cast<RefCounted_142502680*>(p60);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p60);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p60, 1);
        }
    }

    self->vtbl28 = &DAT_142d485b0;
    IMovementInterface_dtor(&self->vtbl28);
    self->vtbl20 = &DAT_143030290;
    IMovementInterface_dtor(&self->vtbl20);
    MovementPlannerAgent_dtor(self);
}
}   // namespace f4m_142502680

// @f4 0x142502740
// MovementAgentActorState::RegisterWithController   movementagentactorstate.cpp:70
namespace f4m_142502750 {
class MovementAgentActorState;

extern const void* IMovementSetState_TypeString;  // an interface id
extern const void* IMovementQueryState_TypeString;  // an interface id

struct Registry_142502750 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentActorState's vtable); the function's name is not known. Keeps the registry at
// +0x50 and asks it for its two interfaces, stored at +0x20 and +0x28.
void MovementAgentActorState_RegisterWithController(MovementAgentActorState* object, Registry_142502750* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142502750**>(bytes + 0x50) = registry;
    registry->Find(&IMovementSetState_TypeString, bytes + 0x20);
    (*reinterpret_cast<Registry_142502750**>(bytes + 0x50))->Find(&IMovementQueryState_TypeString, bytes + 0x28);
}
}   // namespace f4m_142502750

// @f4 0x142502790
// MovementAgentActorState::UnregisterWithController   movementagentactorstate.cpp:86
namespace f4m_1425027a0 {
class MovementAgentActorState;

extern const void* IMovementSetState_TypeString;  // an interface id
extern const void* IMovementQueryState_TypeString;  // an interface id

struct Registry_1425027a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentActorState's vtable); the function's name is not known. Withdraws its two
// interfaces from the registry kept at +0x50 and forgets the registry.
void MovementAgentActorState_UnregisterWithController(MovementAgentActorState* object)
{
    Registry_1425027a0*& registry = *reinterpret_cast<Registry_1425027a0**>(reinterpret_cast<char*>(object) + 0x50);
    if (registry) {
        registry->Remove(&IMovementSetState_TypeString);
        registry->Remove(&IMovementQueryState_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_1425027a0

// @f4 0x1425027e0
// MovementAgentActorState::Activate   movementagentactorstate.cpp:99
namespace f4m_1425027f0 {
class MovementAgentActorState;

struct Source_1425027f0 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentActorState's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x4C.
void MovementAgentActorState_Activate(MovementAgentActorState* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x4C) = (*reinterpret_cast<Source_1425027f0**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1425027f0

// @f4 0x142502810
// MovementAgentActorState::Init   movementagentactorstate.cpp:107
namespace f4m_142502820 {
struct Object
{
    uint8_t unknown000[0x58];
    uint32_t unknown058;
    uint8_t unknown05c[0x14];
    uint32_t unknown070;
};

struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t* value);
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050(uint8_t* flag);
};

void MovementAgentActorState_Init(Object* object, Source* source)
{
    uint32_t value;
    source->unknown020(&value);
    object->unknown070 = value;
    uint8_t flag = 1;
    source->unknown050(&flag);
    object->unknown058 = flag ? 1 : 2;
}
}   // namespace f4m_142502820

// @f4 0x142502870
// MovementAgentActorState::GetAgentType   movementagentactorstate.cpp:121
namespace f4m_142502880 {
struct FixedString;

extern FixedString typeString_f;
extern uint32_t DAT_1465948a8;
void QClassAgentType_2_destroy_typeString();

void BSFixedString_ctor(FixedString* text, const char* value);
int atexit_f(void (*callback)());

FixedString* MovementAgentActorState_GetAgentType()
{
    FixedString* label = &typeString_f;
    if (!(DAT_1465948a8 & 1))
    {
        DAT_1465948a8 |= 1;
        BSFixedString_ctor(label, "Actor State");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return label;
}
}   // namespace f4m_142502880

// @f4 0x1425028d0
// MovementAgentActorState::QClassAgentType   movementagentactorstate.cpp:128
namespace f4m_1425028e0 {
extern int DAT_1465948a8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementAgentActorState_QClassAgentType()
{
    if ((DAT_1465948a8 & 1) == 0)
    {
        DAT_1465948a8 = DAT_1465948a8 | 1;
        BSFixedString_ctor(typeString_f, "Actor State");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_1425028e0

// @f4 0x142502930
// MovementAgentActorState::GetAgentSaveType   movementagentactorstate.cpp:136
namespace f4m_142502940 {
// Reports the object's type tag.
char MovementAgentActorState_GetAgentSaveType()
{
    return 0x0A;
}
}   // namespace f4m_142502940

// @f4 0x142502940
// MovementAgentActorState::QClassAgentSaveType   movementagentactorstate.cpp:143
namespace f4m_142502950 {
// Returns a small constant tag.
unsigned char MovementAgentActorState_QClassAgentSaveType()
{
    return 0x0A;
}
}   // namespace f4m_142502950

// @f4 0x142502b50
// MovementAgentActorState::UpdateLargeDelta   movementagentactorstate.cpp:189
namespace f4m_142502b60 {
class MovementAgentActorState;

void MovementAgentActorState_UpdateLargeDelta(MovementAgentActorState*)
{
}
}   // namespace f4m_142502b60

// @f4 0x142502b60
// MovementAgentActorState::SetFaceTarget   movementagentactorstate.cpp:195
namespace f4m_142502b70 {
extern const float DAT_142c48d60;  // a float constant
extern const float DAT_1438a5da0;  // a float setting

struct Self_142502b70 {
    virtual void Unused0();
    virtual void Update(void* context, float first, float second);
};

// src: RTTI (slot 2 of MovementAgentActorState's vtable); the function's name is not known. Calls the object's second
// virtual function with the context it is given, DAT_1438a5da0 and DAT_142c48d60.
void MovementAgentActorState_SetFaceTarget(Self_142502b70* object, void* context)
{
    object->Update(context, DAT_1438a5da0, DAT_142c48d60);
}
}   // namespace f4m_142502b70

// @f4 0x142502c50
// MovementAgentActorState::QFaceTarget   movementagentactorstate.cpp:228
namespace f4m_142502c60 {
class MovementAgentActorState;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 1 of MovementAgentActorState's vtable); the function's name is not known. Takes and drops the read
// lock at +0x40 and returns the interface at +0x8.
char* MovementAgentActorState_QFaceTarget(MovementAgentActorState* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    {
        BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x40));
    }
    return bytes + 8;
}
}   // namespace f4m_142502c60

// @f4 0x142502df0
// MovementAgentActorState::SaveGame   movementagentactorstate.cpp:285
namespace f4m_142502e00 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class MovementSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the actor's movement data (a point at +0x10, a speed at +0x28)
struct MovementActorData {
    uint8_t unk00[0x10];
    float x;       // 10
    float y;       // 14
    float z;       // 18
    uint8_t unk1C[0xc];
    float speed;   // 28
};

// src: RTTI (.?AVMovementAgentActorState@@, a MovementAgent); fields from this function
struct MovementAgentActorStateView {
    uint8_t unk00[0x30];
    uint8_t unk30[0x28];       // 30
    uint32_t unk58;            // 58
    uint8_t unk5C[4];
    MovementActorData* data;   // 60
    uint8_t unk68[8];
    uint32_t unk70;            // 70
};

void BSPathingFaceTarget_Write(void* value, MovementSaveStream* stream);   // saves the member at +0x30

// src: RTTI (slot 11 of MovementAgentActorState's vtable); the function's name is not known. Saves the member at
// +0x30, the data's point and speed, then the values at +0x58 and +0x70.
void MovementAgentActorState_SaveGame(MovementAgentActorStateView* state, MovementSaveStream* stream)
{
    BSPathingFaceTarget_Write(state->unk30, stream);
    MovementActorData* data = state->data;
    stream->WriteFloat(data->x);
    stream->WriteFloat(data->y);
    stream->WriteFloat(data->z);
    stream->WriteFloat(state->data->speed);
    stream->WriteUInt32(state->unk58);
    stream->WriteUInt32(state->unk70);
}
}   // namespace f4m_142502e00

// @f4 0x1425032f0
// WeightedModifier<BSTSmartPointer<IMovementParameters,BSTSmartPointerIntrusiveRefCount> >::operator=   movementmodifiers.h:76
namespace f4m_142503300 {
struct RefCounted_141341290 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Obj_141341290 {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted_141341290* ptr;
};

typedef void (*FUN_VTABLE_DTOR_141341290)(RefCounted_141341290*, int);

extern "C" Obj_141341290* WeightedModifier_op_assign(Obj_141341290* self, Obj_141341290* src)
{
    self->unk00 = src->unk00;
    RefCounted_141341290* newPtr = src->ptr;
    RefCounted_141341290* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_VTABLE_DTOR_141341290 dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR_141341290>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_142503300

// @f4 0x1425034a0
// IMovementSetState::`scalar deleting destructor'
namespace f4m_1425034b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetState, vtable slot 0 is its scalar deleting destructor)
class IMovementSetState
{
public:
	virtual ~IMovementSetState() { IMovementInterface_dtor(this); }

	void* IMovementSetState_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetState::IMovementSetState_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetState::~IMovementSetState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425034b0

// @f4 0x142503500
// MovementAgentActorState::`scalar deleting destructor'
namespace f4m_142503510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgentActorState_dtor(void*, int);

void* MovementAgentActorState_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementAgentActorState_dtor(apArg1, apArg2);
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
}   // namespace f4m_142503510

// @f4 0x142b3aa60
// `dynamic initializer for 'IMovementQueryState::TypeString''   movementagentactorstate.cpp:40
namespace f4m_142b3aa70 {
class BSFixedString;

extern BSFixedString IMovementQueryState_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStateFixedString()
{
    BSFixedString_ctor(&IMovementQueryState_TypeString, "IMovementQueryState");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3aa70

// @f4 0x142b3aa90
// `dynamic initializer for 'IMovementSetState::TypeString''   movementagentactorstate.cpp:39
namespace f4m_142b3aaa0 {
class BSFixedString;

extern BSFixedString IMovementSetState_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString_2();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetStateFixedString()
{
    BSFixedString_ctor(&IMovementSetState_TypeString, "IMovementSetState");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_142b3aaa0

// @f4 0x142b3ac90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3aca0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3aca0

// @f4 0x142b3acb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3acc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3acc0

// @f4 0x142b3acd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3ace0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3ace0

// @f4 0x142c02790
// `dynamic atexit destructor for 'IMovementQueryState::TypeString''
namespace f4m_142c027a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryState_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryState_TypeString); }
}   // namespace f4m_142c027a0

// @f4 0x142c027a0
// `dynamic atexit destructor for 'IMovementSetState::TypeString''
namespace f4m_142c027b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetState_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementSetState_TypeString); }
}   // namespace f4m_142c027b0

// @f4 0x142c027b0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementAgentActorState''
namespace f4m_142c027c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594898;

void destroy_autoRegisterMovementAgentActorState()
{
    DAT_146594898 = &DAT_142c69048;
}
}   // namespace f4m_142c027c0

// @f4 0x142c02800
// `MovementAgentActorState::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c02810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c02810
