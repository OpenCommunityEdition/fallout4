#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140798080
// PathingRequestRotate::PathingRequestRotate   pathingrequestrotate.cpp:24
namespace f4m_140798090 {
// Constructs the base request.  src: reasoned name
extern "C" void* PathingRequest_ctor(void* aSelf);

// The PathingRequestRotate virtual table.  src: symbol map
extern "C" char DAT_142d01158[];

// The object being constructed.  src: reasoned name
struct Self
{
    void* m_pVtbl;              // 0x00
    char pad008[0xd0];
    unsigned int m_uFlagsD8;    // 0xD8
};

// Constructs the rotate pathing request.  src: reasoned name
Self* PathingRequestRotate_ctor(Self* self)
{
    PathingRequest_ctor(self);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = DAT_142d01158;
    self->m_uFlagsD8 |= 0x200;
    return self;
}
}   // namespace f4m_140798090

// @f4 0x140798130
// PathingRequestRotate::GetType   pathingrequestrotate.cpp:46
namespace f4m_140798140 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestRotate_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestRotate", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798140

// @f4 0x140798170
// PathingRequestRotate::GetClassType   pathingrequestrotate.cpp:53
namespace f4m_140798180 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestRotate_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestRotate", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798180

// @f4 0x140798510
// BSTDerivedCreator<PathingRequestRotate,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140798520 {
// src: PC_PDB_2019 0x140798520 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d01158[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void PathingRequest_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* BSTDerivedCreator_Create(uint8_t* self)
{
    uint8_t* r0;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)0x140, 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        PathingRequest_ctor(r0);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d01158;
        *(uint32_t*)(r0 + 0xd8) = (((uint32_t*)(r0 + 0xd8))[0] | 0x200);
        return r0;
    } else {
        return 0;
    }
}
}   // namespace f4m_140798520

// @f4 0x1407985c0
// BSPathingRequest::SetSkipRepathRestrictions   bspathingrequest.h:319
namespace f4m_1407985d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAtD8Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[54] |= 0x200;
    } else {
        fields[54] &= ~0x200;
    }
}
}   // namespace f4m_1407985d0

// @f4 0x142a66540
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestRotate''   pathingrequestrotate.cpp:18
namespace f4m_142a66550 {
extern int icrc;
extern unsigned char DAT_145a07600[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestRotate();

void init_autoRegisterPathingRequestRotate()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestRotate", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07600, icrc);
    atexit_f(destroy_autoRegisterPathingRequestRotate);
}
}   // namespace f4m_142a66550

// @f4 0x142bbe5b0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestRotate''
namespace f4m_142bbe5c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07600;

void destroy_autoRegisterPathingRequestRotate()
{
    DAT_145a07600 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5c0
