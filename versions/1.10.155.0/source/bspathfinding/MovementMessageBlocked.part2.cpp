#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142536850
// MovementMessageBlocked::MovementMessageBlocked   movementmessageblocked.cpp:29
namespace f4m_142536860 {
extern void* DAT_143032f18[];

void** MovementMessageBlocked_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_143032f18;
	return apThis;
}
}   // namespace f4m_142536860

// @f4 0x142536870
// MovementMessageBlocked::~MovementMessageBlocked   movementmessageblocked.cpp:35
namespace f4m_142536880 {
extern char DAT_143032f18;
void MovementMessage_dtor(void *object);

void MovementMessageBlocked_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_143032f18;
  MovementMessage_dtor(object);
}
}   // namespace f4m_142536880

// @f4 0x142536890
// MovementMessageBlocked::GetType   movementmessageblocked.cpp:42
namespace f4m_1425368a0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageBlocked_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageBlocked", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1425368a0

// @f4 0x1425368d0
// MovementMessageBlocked::GetClassType   movementmessageblocked.cpp:50
namespace f4m_1425368e0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageBlocked_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageBlocked", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1425368e0

// @f4 0x142536910
// MovementMessageBlocked::Write   movementmessageblocked.cpp:61
namespace f4m_142536920 {
class MovementMessageBlocked;

void MovementMessageBlocked_Write(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536920

// @f4 0x142536920
// MovementMessageBlocked::Read   movementmessageblocked.cpp:69
namespace f4m_142536930 {
class MovementMessageBlocked;

void MovementMessageBlocked_Read(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536930

// @f4 0x142536930
// MovementMessageBlocked::FixupNumericID   movementmessageblocked.cpp:77
namespace f4m_142536940 {
class MovementMessageBlocked;

void MovementMessageBlocked_FixupNumericID(MovementMessageBlocked*)
{
}
}   // namespace f4m_142536940

// @f4 0x142536c30
// MovementMessageBlocked::`scalar deleting destructor'
namespace f4m_142536c40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageBlocked, vtable slot 0 is its scalar deleting destructor)
class MovementMessageBlocked
{
public:
	virtual ~MovementMessageBlocked() { MovementMessage_dtor(this); }

	void* MovementMessageBlocked_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageBlocked::MovementMessageBlocked_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageBlocked::~MovementMessageBlocked();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142536c40

// @f4 0x142536c90
// BSTDerivedCreator<MovementMessageBlocked,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142536ca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032f18[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, uint32_t zero);
}

static inline void* HeapAlloc(uint64_t size) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, 0);
}

void* BSTDerivedCreator_Create(void) {
    void** obj = static_cast<void**>(HeapAlloc(16));
    if (obj != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = 0;
        obj[0] = DAT_143032f18;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_142536ca0

// @f4 0x142b3c540
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageBlocked''   movementmessageblocked.cpp:23
namespace f4m_142b3c550 {
extern int icrc;
extern unsigned char DAT_146594a90[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageBlocked();

void init_autoRegisterMovementMessageBlocked()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageBlocked", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594a90, icrc);
    atexit_f(destroy_autoRegisterMovementMessageBlocked);
}
}   // namespace f4m_142b3c550

// @f4 0x142c03180
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageBlocked''
namespace f4m_142c03190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594a90;

void destroy_autoRegisterMovementMessageBlocked()
{
    DAT_146594a90 = &DAT_142d484d8;
}
}   // namespace f4m_142c03190
