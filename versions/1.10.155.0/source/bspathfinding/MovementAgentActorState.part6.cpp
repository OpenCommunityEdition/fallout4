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
