#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"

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
