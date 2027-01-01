#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <functional>
#include <new>
#include "MemoryManager.h"

// @f4 0x141331350
// GameScript::Internal::LOSEventData::PreSave   bgsgamescriptloseventhandler.cpp:260
namespace f4m_141331360 {
// Does nothing (an empty override or callback).
void Internal_LOSEventData_PreSave()
{
}
}   // namespace f4m_141331360

// @f4 0x141334d40
// GameScript::Internal::LOSEventData::~LOSEventData   bgsgamescriptloseventhandler.cpp:62
namespace f4m_141334d50 {
extern uint8_t DAT_142d90478[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSScript_Object_dtor(uint64_t);
extern uint32_t BSScript_Object_DecRef(uint64_t);

void Internal_LOSEventData_dtor(uint64_t *argument1)
{
  int64_t value1;
  int value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142d90478);
  if (value1 != 0) {
    value2 = BSScript_Object_DecRef((uint64_t)(value1));
    if (value2 == 0) {
      BSScript_Object_dtor((uint64_t)(value1));
      if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
      }
      MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
      return;
    }
  }
  return;
}
}   // namespace f4m_141334d50

// @f4 0x141335360
// GameScript::Internal::LOSDetectionEventData::`scalar deleting destructor'
namespace f4m_141335370 {
extern int DAT_1438cce00;      // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void Internal_LOSEventData_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// Scalar deleting destructor: destroys the object and frees it through the game heap when asked.
void* Internal_LOSDetectionEventData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Internal_LOSEventData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141335370

// @f4 0x141335430
// GameScript::Internal::LOSEventData::`scalar deleting destructor'
namespace f4m_141335440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void Internal_LOSEventData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Internal_LOSEventData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Internal_LOSEventData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141335440

// @f4 0x141335610
// GameScript::Internal::LOSDirectEventData::ChangeNodes   bgsgamescriptloseventhandler.cpp:225
namespace f4m_141335620 {
// Assigns one fixed string to another.  src: traced callee
extern "C" void BSFixedString_op_assign(void* pDestination, void* pSource);

// The object holding the two fixed strings.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x30];
    uint8_t m_kField30[8];   // +0x30
    uint8_t m_kField38[8];   // +0x38
};

// Copies the two fixed strings into the object.  src: reasoned name
//
// The second source is saved in rdi across the first assignment, and the
// second assignment becomes the tail `lea rcx,[rbx+0x38]; mov rdx,rdi; jmp`.
void Internal_LOSDirectEventData_ChangeNodes(Self* self, void* pFirst, void* pSecond)
{
    BSFixedString_op_assign(&self->m_kField30, pFirst);
    BSFixedString_op_assign(&self->m_kField38, pSecond);
}
}   // namespace f4m_141335620

// @f4 0x141335b70
// GameScript::Internal::LOSDetectionEventData::LOSType   bgsgamescriptloseventhandler.cpp:183
namespace f4m_141335b80 {
// src: RTTI (GameScript::Internal::LOSDetectionEventData)
namespace GameScript {
namespace Internal {

class LOSDetectionEventData {
public:
    virtual int Internal_LOSDetectionEventData_LOSType();
};

}
}

// Virtual slot 2 of the event data vtable; always reports zero.
int GameScript::Internal::LOSDetectionEventData::Internal_LOSDetectionEventData_LOSType()
{
    return 0;
}
}   // namespace f4m_141335b80

// @f4 0x141335b80
// GameScript::Internal::LOSDirectEventData::LOSType   bgsgamescriptloseventhandler.cpp:232
namespace f4m_141335b90 {
// src: reasoned - constant getter
int Internal_LOSDirectEventData_LOSType()
{
    return 1;
}
}   // namespace f4m_141335b90

// @f4 0x141335b90
// GameScript::Internal::LOSEventData::Matches   bgsgamescriptloseventhandler.cpp:68
namespace f4m_141335ba0 {
// A value holder: the pointer at 0x10.  src: reasoned name
struct Holder {
    uint8_t pad000[0x10];
    void* value;  // 0x10
};

// The compared value record: its pointer first.  src: reasoned name
struct ValueRecord {
    void* value;  // 0x00
};

// Tells whether the holder holds the same pointer as the record.  src: reasoned name
bool Internal_LOSEventData_Matches(Holder* self, ValueRecord* other)
{
    return self->value == other->value;
}
}   // namespace f4m_141335ba0

// @f4 0x141335ba0
// GameScript::Internal::LOSEventData::Matches   bgsgamescriptloseventhandler.cpp:78
namespace f4m_141335bb0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};



unsigned char Internal_LOSEventData_Matches_2(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	unsigned __int64 v0 = apArg1->u0;
	if (apThis->u10 == v0)
	{
	if (apThis->u18 == auiArg2)
	{
	if (apThis->u20 == auiArg3)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_141335bb0
