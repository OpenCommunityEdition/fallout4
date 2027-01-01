#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <atomic>
#include <locale>

// @f4 0x142554140
// MovementMessagePathEvent::Write   movementmessagenewpath.cpp:76
namespace f4m_142554150 {
class MovementMessagePathEvent;

struct Receiver_142554150 {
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
    virtual void Unused10();
    virtual void Unused11();
    virtual void Receive(void* event);
};

// src: RTTI (slot 3 of MovementMessagePathEvent's vtable, shared by its path-complete, failed and cleared messages); the
// function's name is not known. Hands the message's data (at +0x10) to the receiver's thirteenth virtual function.
void MovementMessagePathEvent_Write(MovementMessagePathEvent* object, Receiver_142554150* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142554150

// @f4 0x142554160
// MovementMessagePathEvent::Read   movementmessagenewpath.cpp:84
namespace f4m_142554170 {
class MovementMessagePathEvent;

struct Receiver_142554170 {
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
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Receive(void* event);
};

// src: RTTI (slot 4 of MovementMessagePathEvent's vtable, shared by its path-complete, failed and cleared messages); the
// function's name is not known. Hands the message's data (at +0x10) to the receiver's fourteenth virtual function.
void MovementMessagePathEvent_Read(MovementMessagePathEvent* object, Receiver_142554170* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142554170

// @f4 0x1425541e0
// MovementMessageNewPath::Write   movementmessagenewpath.cpp:101
namespace f4m_1425541f0 {
class MovementMessageNewPath;

struct Receiver_1425541f0 {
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
    virtual void Unused10();
    virtual void Unused11();
    virtual void ReceivePath(void* path);
    virtual void ReceiveData(void* data);
};

// src: RTTI (slot 3 of the vtables of MovementMessageNewPath and MovementMessageUpdateRequestImmediate); the
// function's name is not known. Hands the message's path (+0x10) and data (+0x18) to the receiver.
void MovementMessageNewPath_Write(MovementMessageNewPath* object, Receiver_1425541f0* receiver)
{
    char* bytes = reinterpret_cast<char*>(object);
    receiver->ReceivePath(bytes + 0x10);
    receiver->ReceiveData(bytes + 0x18);
}
}   // namespace f4m_1425541f0

// @f4 0x142554220
// MovementMessageNewPath::Read   movementmessagenewpath.cpp:111
namespace f4m_142554230 {
struct Stream_142554230
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Serialize1(void* field);    // slot 13 (0x68)
    virtual void Serialize2(void* field);    // slot 14 (0x70)
};

class MovementMessageNewPath
{
public:
    void MovementMessageNewPath_Read(Stream_142554230* stream);

    char pad[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
};

void MovementMessageNewPath::MovementMessageNewPath_Read(Stream_142554230* stream)
{
    stream->Serialize1(&first);
    stream->Serialize2(&second);
}
}   // namespace f4m_142554230

// @f4 0x142554290
// MovementMessagePathComplete::MovementMessagePathComplete   movementmessagenewpath.cpp:131
namespace f4m_1425542a0 {
// src: Bethesda's BSTSmartPointer (intrusive count at the given offset)
struct MovementPathRef_1425542a0
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

struct MovementOwnerRef_1425542a0
{
    volatile long refCount; // 0x00
};

template <class T>
struct SmartPtr_1425542a0
{
    SmartPtr_1425542a0(const SmartPtr_1425542a0& rhs) : ptr(rhs.ptr)
    {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
    T* ptr;
};

// src: Bethesda's intrusive reference count base
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI
class MovementMessagePathEvent : public BSIntrusiveRefCounted
{
public:
    MovementMessagePathEvent(const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path) : path(path) {}
    virtual ~MovementMessagePathEvent();

    SmartPtr_1425542a0<MovementPathRef_1425542a0> path; // 0x10
};

// src: RTTI
class MovementMessagePathComplete : public MovementMessagePathEvent
{
public:
    MovementMessagePathComplete(const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path,
                                const SmartPtr_1425542a0<MovementOwnerRef_1425542a0>& owner)
        : MovementMessagePathEvent(path), owner(owner)
    {
    }
    virtual ~MovementMessagePathComplete();

    MovementMessagePathComplete* MovementMessagePathComplete_ctor(const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path,
                                               const SmartPtr_1425542a0<MovementOwnerRef_1425542a0>& owner);

    SmartPtr_1425542a0<MovementOwnerRef_1425542a0> owner; // 0x18
};

// Constructor.
MovementMessagePathComplete* MovementMessagePathComplete::MovementMessagePathComplete_ctor(
    const SmartPtr_1425542a0<MovementPathRef_1425542a0>& path, const SmartPtr_1425542a0<MovementOwnerRef_1425542a0>& owner)
{
    this->MovementMessagePathComplete::MovementMessagePathComplete(path, owner);
    return this;
}
}   // namespace f4m_1425542a0

// @f4 0x1425543c0
// MovementMessagePathFailed::MovementMessagePathFailed   movementmessagenewpath.cpp:154
namespace f4m_1425543d0 {
extern uint8_t DAT_143035c58[];
extern uint8_t DAT_143035cd8[];

uint64_t * MovementMessagePathFailed_ctor(uint64_t *argument1,int64_t *argument2,uint64_t *argument3)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143035c58;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143035cd8;
  argument1[3] = *argument3;
  value1 = (int *)*argument3;
  if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
  }
  return argument1;
}
}   // namespace f4m_1425543d0

// @f4 0x1425544f0
// MovementMessagePathCleared::MovementMessagePathCleared   movementmessagenewpath.cpp:177
namespace f4m_142554500 {
extern uint8_t DAT_143035c58[];
extern uint8_t DAT_143035d18[];

uint64_t * MovementMessagePathCleared_ctor(uint64_t *argument1,int64_t *argument2,uint64_t *argument3)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143035c58;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143035d18;
  argument1[3] = *argument3;
  value1 = (int *)*argument3;
  if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
  }
  return argument1;
}
}   // namespace f4m_142554500

// @f4 0x1425550e0
// BSTDerivedCreator<MovementMessagePathComplete,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_1425550f0 {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct MovementPathHandle {
    MovementPathHandle()
    {
        value = 0;
    }

    void* value;
};

class MovementMessage {
public:
    MovementMessage()
    {
        type = 0;
        agent = 0;
    }

    virtual void Slot0();

    uint32_t type;
    void* agent;
};

class MovementMessagePathComplete : public MovementMessage {
public:
    MovementMessagePathComplete()
    {
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot1();

    MovementPathHandle path;
};

// Creates a path-complete movement message from the pool, or returns null when the allocation fails.
MovementMessagePathComplete* BSTDerivedCreator_Create()
{
    return new MovementMessagePathComplete;
}
}   // namespace f4m_1425550f0

// @f4 0x142555150
// BSTDerivedCreator<MovementMessagePathFailed,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142555160 {
// Creates a MovementMessagePathFailed message on the game heap.  src: RTTI (vtable name)

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class MovementMessage
{
public:
	MovementMessage() : unk08(0), unk10(0) {}

	virtual void Unk00() = 0;

	static void* operator new(size_t a_size)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		return DAT_1438cc980.MemoryManager_Allocate(a_size, 0, false);
	}

	uint32_t unk08;  // 08
	uint64_t unk10;  // 10
};

struct PathPointer
{
	PathPointer() : ptr(0) {}

	void* ptr;  // 00
};

class MovementMessagePathFailed : public MovementMessage  // src: RTTI
{
public:
	MovementMessagePathFailed() {}

	virtual void Unk00();

	PathPointer unk18;  // 18
};

MovementMessagePathFailed* BSTDerivedCreator_Create_2()
{
	return new MovementMessagePathFailed();
}
}   // namespace f4m_142555160

// @f4 0x142555220
// MovementMessagePathCleared::GetType   movementmessagenewpath.h:177
namespace f4m_142555230 {
extern int DAT_145ac6804;
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);

int MovementMessagePathCleared_GetType()
{
    if (DAT_145ac6804 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    return DAT_145ac6804;
}
}   // namespace f4m_142555230

// @f4 0x142555260
// MovementMessagePathComplete::GetType   movementmessagenewpath.h:125
namespace f4m_142555270 {
extern int DAT_145ac6800;
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);

int MovementMessagePathComplete_GetType()
{
    if (DAT_145ac6800 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145ac6800, "MovementMessagePathComplete", 0, 0);
    }
    return DAT_145ac6800;
}
}   // namespace f4m_142555270

// @f4 0x1425552a0
// MovementMessagePathFailed::GetType   movementmessagenewpath.h:151
namespace f4m_1425552b0 {
extern int DAT_145ac6804;
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);

int MovementMessagePathFailed_GetType()
{
    if (DAT_145ac6804 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    return DAT_145ac6804;
}
}   // namespace f4m_1425552b0

// @f4 0x142b3fae0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageNewPath''   movementmessagenewpath.cpp:25
namespace f4m_142b3faf0 {
extern int DAT_145ac67f8;
extern unsigned char DAT_146594fc0[];
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageNewPath();

void init_autoRegisterMovementMessageNewPath()
{
    if (DAT_145ac67f8 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145ac67f8, "MovementMessageNewPath", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594fc0, DAT_145ac67f8);
    atexit_f(destroy_autoRegisterMovementMessageNewPath);
}
}   // namespace f4m_142b3faf0

// @f4 0x142b3fb30
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessagePathComplete''   movementmessagenewpath.cpp:26
namespace f4m_142b3fb40 {
extern int DAT_145ac6800;
extern unsigned char DAT_146594fc8[];
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);
void AutoRegisterPathing_ctor_2(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessagePathComplete();

void init_autoRegisterMovementMessagePathComplete()
{
    if (DAT_145ac6800 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145ac6800, "MovementMessagePathComplete", 0, 0);
    }
    AutoRegisterPathing_ctor_2(DAT_146594fc8, DAT_145ac6800);
    atexit_f(destroy_autoRegisterMovementMessagePathComplete);
}
}   // namespace f4m_142b3fb40

// @f4 0x142b3fb80
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessagePathFailed''   movementmessagenewpath.cpp:27
namespace f4m_142b3fb90 {
extern int DAT_145ac6804;
extern unsigned char DAT_146594fd0[];
void BSCRC32_GenerateCRC_2(void*, const char*, int, int);
void AutoRegisterPathing_ctor_3(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessagePathFailed();

void init_autoRegisterMovementMessagePathFailed()
{
    if (DAT_145ac6804 == 0)
    {
        BSCRC32_GenerateCRC_2(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    AutoRegisterPathing_ctor_3(DAT_146594fd0, DAT_145ac6804);
    atexit_f(destroy_autoRegisterMovementMessagePathFailed);
}
}   // namespace f4m_142b3fb90

// @f4 0x142c03e70
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageNewPath''
namespace f4m_142c03e80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594fc0;

void destroy_autoRegisterMovementMessageNewPath()
{
    DAT_146594fc0 = &DAT_142d484d8;
}
}   // namespace f4m_142c03e80

// @f4 0x142c03e80
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessagePathComplete''
namespace f4m_142c03e90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594fc8;

void destroy_autoRegisterMovementMessagePathComplete()
{
    DAT_146594fc8 = &DAT_142d484d8;
}
}   // namespace f4m_142c03e90

// @f4 0x142c03e90
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessagePathFailed''
namespace f4m_142c03ea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594fd0;

void destroy_autoRegisterMovementMessagePathFailed()
{
    DAT_146594fd0 = &DAT_142d484d8;
}
}   // namespace f4m_142c03ea0
