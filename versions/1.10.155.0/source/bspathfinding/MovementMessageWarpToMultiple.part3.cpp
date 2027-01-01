#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x142535d50
// MovementMessageWarpToMultiple::MovementMessageWarpToMultiple   movementmessagewarptomultiple.cpp:31
namespace f4m_142535d60 {
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);

class MovementMessageWarpToLocation;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};
 
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple();
    ~MovementMessageWarpToMultiple();

private:
    BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> LocationsA;
};

// src: PC_PDB_2019 0x142535d60
MovementMessageWarpToMultiple::MovementMessageWarpToMultiple() {}
}   // namespace f4m_142535d60

// @f4 0x142535da0
// MovementMessageWarpToMultiple::~MovementMessageWarpToMultiple   movementmessagewarptomultiple.cpp:37
namespace f4m_142535db0 {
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
extern void* DAT_143032e38[];
void BSTArray_dtor(void* apThis);
void MovementMessage_dtor(Object* apThis);

void MovementMessageWarpToMultiple_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143032e38;
	BSTArray_dtor(&apThis->k10);
	MovementMessage_dtor(apThis);
}
}   // namespace f4m_142535db0

// @f4 0x142535dd0
// MovementMessageWarpToMultiple::GetType   movementmessagewarptomultiple.cpp:44
namespace f4m_142535de0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535de0

// @f4 0x142535e10
// MovementMessageWarpToMultiple::GetClassType   movementmessagewarptomultiple.cpp:52
namespace f4m_142535e20 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142535e20

// @f4 0x142535e60
// MovementMessageWarpToMultiple::Write   movementmessagewarptomultiple.cpp:72
namespace f4m_142535e70 {
// src: RTTI (MovementMessageWarpToMultiple, virtual slot 3) and a reasoned name: writes the number of warp targets to
// the stream, then lets each 0x50-byte target write itself through the same slot.

class MessageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

class WarpTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    char unk08[0x50 - 0x08];
};

// src: RTTI (MovementMessage)
class MovementMessage
{
public:
    virtual ~MovementMessage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    void* unk08;   // 08
};

// src: RTTI (MovementMessageWarpToMultiple)
class MovementMessageWarpToMultiple : public MovementMessage
{
public:
    void Write(MessageStream& stream);

    BSTArrayHeapAllocator targets;   // 10: WarpTarget block
    BSTArrayBase targetCount;        // 20
};

void MovementMessageWarpToMultiple::Write(MessageStream& stream)
{
    uint32_t count = targetCount.size;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        WarpTarget& target = ((WarpTarget*)targets.data)[i];
        target.Write(stream);
    }
}
}   // namespace f4m_142535e70

// @f4 0x142535ed0
// MovementMessageWarpToMultiple::Read   movementmessagewarptomultiple.cpp:80
namespace f4m_142535ee0 {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void BSPathingStream_Trait_Read(unsigned __int64, void*);
void MovementMessageWarpToMultiple_Read(Obj* self, unsigned __int64 a) { BSPathingStream_Trait_Read(a, self->m_arr); }
}   // namespace f4m_142535ee0

// @f4 0x142535ef0
// MovementMessageWarpToMultiple::FixupNumericID   movementmessagewarptomultiple.cpp:88
namespace f4m_142535f00 {
class MovementMessageWarpToMultiple;

void MovementMessageWarpToMultiple_FixupNumericID(MovementMessageWarpToMultiple*)
{
}
}   // namespace f4m_142535f00

// @f4 0x142536400
// MovementMessageWarpToMultiple::`scalar deleting destructor'
namespace f4m_142536410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032e38[];
void BSTArray_dtor(void* ptr);
void MovementMessage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementMessageWarpToMultiple_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_143032e38;
    BSTArray_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    MovementMessage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142536410

// @f4 0x142b3c4f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageWarpToMultiple''   movementmessagewarptomultiple.cpp:24
namespace f4m_142b3c500 {
extern int icrc;
extern unsigned char DAT_146594a80[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageWarpToMultiple();

void init_autoRegisterMovementMessageWarpToMultiple()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageWarpToMultiple", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a80, icrc);
    atexit_f(destroy_autoRegisterMovementMessageWarpToMultiple);
}
}   // namespace f4m_142b3c500

// @f4 0x142c03170
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageWarpToMultiple''
namespace f4m_142c03180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a80;

void destroy_autoRegisterMovementMessageWarpToMultiple()
{
    DAT_146594a80 = &DAT_142d484d8;
}
}   // namespace f4m_142c03180
