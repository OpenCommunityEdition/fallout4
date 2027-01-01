#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <atomic>
#include <locale>

// @f4 0x1425540b0
// MovementMessage::~MovementMessage   movementmessagenewpath.cpp:35
namespace f4m_1425540c0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d48458[];
}

void MovementMessage_dtor(void* self)
{
    *(void**)self = DAT_142d48458;
}
}   // namespace f4m_1425540c0

// @f4 0x1425540d0
// MovementMessage::FixupNumericID   movementmessagenewpath.cpp:41
namespace f4m_1425540e0 {
class MovementMessage;

// src: RTTI (slot 5 of MovementMessage's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessage_FixupNumericID(MovementMessage* object)
{
}
}   // namespace f4m_1425540e0

// @f4 0x1425540e0
// MovementMessage::GetPathFollowerActionInterface   movementmessagenewpath.cpp:46
namespace f4m_1425540f0 {
class MovementMessage;

int MovementMessage_GetPathFollowerActionInterface(const MovementMessage*)
{
    return 0;
}
}   // namespace f4m_1425540f0

// @f4 0x1425540f0
// MovementMessagePathEvent::~MovementMessagePathEvent   movementmessagenewpath.cpp:69
namespace f4m_142554100 {
extern char DAT_142d48458[];
extern char DAT_143035c58[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MovementMessagePathEvent_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_143035c58;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(arg0) = DAT_142d48458;
}
}   // namespace f4m_142554100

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

// @f4 0x142554180
// MovementMessagePathEvent::FixupNumericID   movementmessagenewpath.cpp:92
namespace f4m_142554190 {
class MovementMessageNewPath;

// src: RTTI (slot 5 of MovementMessageNewPath's vtable, shared with 5 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessagePathEvent_FixupNumericID(MovementMessageNewPath* object)
{
}
}   // namespace f4m_142554190

// @f4 0x142554190
// MovementMessagePathEvent::MovementMessagePathEvent   movementmessagenewpath.cpp:54
namespace f4m_1425541a0 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessagePathEvent : RC { virtual ~MovementMessagePathEvent(); W<void*> m10; MovementMessagePathEvent(); };
// src: RTTI
MovementMessagePathEvent::MovementMessagePathEvent() : m10(0) {}
}   // namespace f4m_1425541a0

// @f4 0x1425541b0
// MovementMessagePathEvent::MovementMessagePathEvent   movementmessagenewpath.cpp:63
namespace f4m_1425541c0 {
struct RefObj8 { void* vt; volatile long refCount; };
struct PathEventPtr { RefObj8* p; PathEventPtr(const PathEventPtr& o) : p(o.p) { if (o.p) _InterlockedIncrement(&o.p->refCount); } };
class MovementMessage { public: MovementMessage() : refCount(0) {} virtual ~MovementMessage(); uint32_t refCount; };
class MovementMessagePathEvent : public MovementMessage { public: MovementMessagePathEvent(const PathEventPtr& d); virtual ~MovementMessagePathEvent(); PathEventPtr door; };
MovementMessagePathEvent::MovementMessagePathEvent(const PathEventPtr& d) : door(d) {}
}   // namespace f4m_1425541c0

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

// @f4 0x1425542e0
// MovementMessagePathComplete::~MovementMessagePathComplete   movementmessagenewpath.cpp:136
namespace f4m_1425542f0 {
struct MemoryManager;
struct MessageOperations;

struct NavmeshBounds
{
    long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const MessageOperations DAT_143035c98;
extern const MessageOperations DAT_143035c58;
extern const MessageOperations DAT_142d48458;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSPathingSolution_dtor(NavmeshBounds* bounds);

inline void FreeMessageData(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

inline void ReleaseBounds(NavmeshBounds* bounds)
{
    if (bounds && _InterlockedDecrement(&bounds->referenceCount) == 0)
    {
        BSPathingSolution_dtor(bounds);
        FreeMessageData(bounds);
    }
}

class PathRequest
{
public:
    virtual ~PathRequest();

    long referenceCount;
};

struct MovementMessage
{
    const MessageOperations* operations;
    uint32_t messageType;
    uint32_t senderId;
};

struct MovementMessagePathEvent : MovementMessage
{
    PathRequest* pathRequest;

    void Destroy()
    {
        PathRequest* request = pathRequest;
        operations = &DAT_143035c58;
        if (request && _InterlockedDecrement(&request->referenceCount) == 0)
            delete request;
        operations = &DAT_142d48458;
    }
};

struct MovementMessagePathComplete : MovementMessagePathEvent
{
    NavmeshBounds* bounds;

    void MovementMessagePathComplete_dtor();
};

void MovementMessagePathComplete::MovementMessagePathComplete_dtor()
{
    NavmeshBounds* previousBounds = bounds;
    operations = &DAT_143035c98;
    ReleaseBounds(previousBounds);
    Destroy();
}
}   // namespace f4m_1425542f0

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

// @f4 0x142554410
// MovementMessagePathFailed::~MovementMessagePathFailed   movementmessagenewpath.cpp:159
namespace f4m_142554420 {
class BSPathingSolution;

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

void BSPathingSolution_dtor(BSPathingSolution* solution) throw();
void MemoryManager_UpdateInitState(void* pool, unsigned int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* block, unsigned int flags) throw();

class BSPathingSolution
{
public:
    volatile long refCount;  // 00
};

class PathEventPayload
{
public:
    virtual void DeleteThis(unsigned int flags) throw() = 0;

    volatile long refCount;  // 08
};

// Intrusive pointer to the pathing solution; the last release destroys it and frees it to the pool.
class PathingSolutionPtr
{
public:
    ~PathingSolutionPtr() throw()
    {
        BSPathingSolution* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BSPathingSolution_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    BSPathingSolution* ptr;
};

class PathEventPayloadPtr
{
public:
    ~PathEventPayloadPtr() throw()
    {
        PathEventPayload* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }

    PathEventPayload* ptr;
};

class MovementMessage
{
public:
    virtual ~MovementMessage() throw() {}

    unsigned long long unk08;  // 08
};

class MovementMessagePathEvent : public MovementMessage
{
public:
    virtual ~MovementMessagePathEvent() throw() {}

    PathEventPayloadPtr payload;  // 10
};

class MovementMessagePathFailed : public MovementMessagePathEvent
{
public:
    virtual ~MovementMessagePathFailed() throw();

    PathingSolutionPtr solution;  // 18
};

// src: RTTI MovementMessagePathFailed (destructor)
MovementMessagePathFailed::~MovementMessagePathFailed() throw()
{
}
}   // namespace f4m_142554420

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

// @f4 0x142554540
// MovementMessagePathCleared::~MovementMessagePathCleared   movementmessagenewpath.cpp:182
namespace f4m_142554550 {
class BSPathingSolution;

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

void BSPathingSolution_dtor(BSPathingSolution* solution) throw();
void MemoryManager_UpdateInitState(void* pool, unsigned int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* block, unsigned int flags) throw();

class BSPathingSolution
{
public: // members
    volatile long refCount;  // 00
};

class PathEventPayload
{
public: // members
    virtual void DeleteThis(unsigned int flags) throw() = 0;

    volatile long refCount;  // 08
};

// Intrusive pointer to the pathing solution; the last release destroys it and frees it to the pool.
class PathingSolutionPtr
{
public: // members
    ~PathingSolutionPtr() throw()
    {
        BSPathingSolution* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BSPathingSolution_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    BSPathingSolution* ptr;
};

class PathEventPayloadPtr
{
public: // members
    ~PathEventPayloadPtr() throw()
    {
        PathEventPayload* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }

    PathEventPayload* ptr;
};

class MovementMessage
{
public: // members
    virtual ~MovementMessage() throw() {}

    unsigned long long unk08;  // 08
};

class MovementMessagePathEvent : public MovementMessage
{
public: // members
    virtual ~MovementMessagePathEvent() throw() {}

    PathEventPayloadPtr payload;  // 10
};

class MovementMessagePathCleared : public MovementMessagePathEvent
{
public: // members
    virtual ~MovementMessagePathCleared() throw();

    PathingSolutionPtr solution;  // 18
};

// src: RTTI MovementMessagePathCleared (destructor)
MovementMessagePathCleared::~MovementMessagePathCleared() throw()
{
}
}   // namespace f4m_142554550

// @f4 0x142554ed0
// MovementMessagePathCleared::`scalar deleting destructor'
namespace f4m_142554ee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessagePathCleared_dtor(void*, int);

void* MovementMessagePathCleared_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementMessagePathCleared_dtor(apArg1, apArg2);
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
}   // namespace f4m_142554ee0

// @f4 0x142554f30
// MovementMessagePathComplete::`scalar deleting destructor'
namespace f4m_142554f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessagePathComplete_dtor(void*, int);

void* MovementMessagePathComplete_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementMessagePathComplete_dtor(apArg1, apArg2);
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
}   // namespace f4m_142554f40

// @f4 0x142554f90
// MovementMessagePathEvent::`scalar deleting destructor'
namespace f4m_142554fa0 {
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
extern unsigned char DAT_142d48458[];
extern unsigned char DAT_143035c58[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* MovementMessagePathEvent_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143035c58;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = DAT_142d48458;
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
}   // namespace f4m_142554fa0

// @f4 0x142555010
// MovementMessagePathFailed::`scalar deleting destructor'
namespace f4m_142555020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessagePathFailed_dtor(void*, int);

void* MovementMessagePathFailed_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementMessagePathFailed_dtor(apArg1, apArg2);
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
}   // namespace f4m_142555020

// @f4 0x142555070
// BSTDerivedCreator<MovementMessageNewPath,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142555080 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class BSPathingRequest;
class BSPathingSolution;

template<class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw();
private:
    T* ptr;
};

class MovementMessagePathEvent : public MovementMessage {
public:
    virtual ~MovementMessagePathEvent();
    BSTSmartPointer<BSPathingRequest> request;
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    virtual ~MovementMessageNewPath();
    BSTSmartPointer<BSPathingSolution> path;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142555080
MovementMessage* BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Create() const
{
    return new MovementMessageNewPath;
}
}   // namespace f4m_142555080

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

// @f4 0x142b3fbd0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3fbe0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3fbe0

// @f4 0x142b3fbf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3fc00 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3fc00

// @f4 0x142b3fc10
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3fc20 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3fc20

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
