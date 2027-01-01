#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1425384f0
// MovementMessageSetStaticPath::MovementMessageSetStaticPath   movementmessagesetstaticpath.cpp:31
namespace f4m_142538500 {
extern void* DAT_143033118[];

void** MovementMessageSetStaticPath_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_143033118;
	return apThis;
}
}   // namespace f4m_142538500

// @f4 0x142538510
// MovementMessageSetStaticPath::MovementMessageSetStaticPath   movementmessagesetstaticpath.cpp:40
namespace f4m_142538520 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};

extern void* DAT_143033118[];

Object* MovementMessageSetStaticPath_ctor_2(Object* apThis, unsigned char auiArg1)
{
	apThis->u8 = 0;
	apThis->u10 = (unsigned char)auiArg1;
	apThis->pVtable = DAT_143033118;
	return apThis;
}
}   // namespace f4m_142538520

// @f4 0x142538530
// MovementMessageSetStaticPath::~MovementMessageSetStaticPath   movementmessagesetstaticpath.cpp:46
namespace f4m_142538540 {
struct DispatchObject142538540 { const void* dispatch; };
extern const char DAT_143033118[];
void MovementMessage_dtor(DispatchObject142538540* self);

void MovementMessageSetStaticPath_dtor(DispatchObject142538540* self)
{
    self->dispatch = DAT_143033118;
    MovementMessage_dtor(self);
}
}   // namespace f4m_142538540

// @f4 0x142538550
// MovementMessageSetStaticPath::GetType   movementmessagesetstaticpath.cpp:53
namespace f4m_142538560 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageSetStaticPath_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageSetStaticPath", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142538560

// @f4 0x142538590
// MovementMessageSetStaticPath::GetClassType   movementmessagesetstaticpath.cpp:61
namespace f4m_1425385a0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageSetStaticPath_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageSetStaticPath", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1425385a0

// @f4 0x1425385d0
// MovementMessageSetStaticPath::Write   movementmessagesetstaticpath.cpp:72
namespace f4m_1425385e0 {
// The first argument: a byte flag sits at offset 0x10.
class FlagHolder
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char flag;
};

// The second argument: a virtual object with the setter in slot 10 (0x50).
class VirtualTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10(unsigned char value);
};

// src: reasoned name (forwards the holder's flag to the target's virtual setter).
void MovementMessageSetStaticPath_Write(FlagHolder* self, VirtualTarget* target)
{
    target->Slot10(self->flag);
}
}   // namespace f4m_1425385e0

// @f4 0x1425385f0
// MovementMessageSetStaticPath::Read   movementmessagesetstaticpath.cpp:80
namespace f4m_142538600 {
class MovementMessageSetStaticPath;

struct Receiver_142538600 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Receive(void* path);
};

// src: RTTI (slot 4 of MovementMessageSetStaticPath's vtable); the function's name is not known. Hands the message's
// path (at +0x10) to the receiver it is given (the receiver's eleventh virtual function).
void MovementMessageSetStaticPath_Read(MovementMessageSetStaticPath* object, Receiver_142538600* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142538600

// @f4 0x142538900
// MovementMessageSetStaticPath::`scalar deleting destructor'
namespace f4m_142538910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageSetStaticPath, vtable slot 0 is its scalar deleting destructor)
class MovementMessageSetStaticPath
{
public:
	virtual ~MovementMessageSetStaticPath() { MovementMessage_dtor(this); }

	void* MovementMessageSetStaticPath_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageSetStaticPath::MovementMessageSetStaticPath_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageSetStaticPath::~MovementMessageSetStaticPath();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538910

// @f4 0x142538960
// BSTDerivedCreator<MovementMessageSetStaticPath,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142538970 {
struct MovementMessageSetStaticPath {
    void* vtable;
    uint32_t field08;
    uint8_t pad0C[12];
};

extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern char DAT_143033118;

void MemoryManager_UpdateInitState(void* heap, int32_t* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

MovementMessageSetStaticPath* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MovementMessageSetStaticPath* message =
        (MovementMessageSetStaticPath*)MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    if (message != nullptr) {
        message->field08 = 0;
        message->vtable = &DAT_143033118;
        return message;
    }
    return nullptr;
}
}   // namespace f4m_142538970

// @f4 0x142b3c6f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageSetStaticPath''   movementmessagesetstaticpath.cpp:25
namespace f4m_142b3c700 {
extern int icrc;
extern unsigned char DAT_146594ac0[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageSetStaticPath();

void init_autoRegisterMovementMessageSetStaticPath()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageSetStaticPath", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594ac0, icrc);
    atexit_f(destroy_autoRegisterMovementMessageSetStaticPath);
}
}   // namespace f4m_142b3c700

// @f4 0x142c031e0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageSetStaticPath''
namespace f4m_142c031f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ac0;

void destroy_autoRegisterMovementMessageSetStaticPath()
{
    DAT_146594ac0 = &DAT_142d484d8;
}
}   // namespace f4m_142c031f0
