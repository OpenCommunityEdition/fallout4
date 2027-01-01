#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>


// 1.10.163: 0x14265d730
namespace f4m_14265d730 {
// The singleton returned for the alternate object type.  src: reasoned name
extern "C" char DAT_14305c3a0[];

extern "C" char* FUN_14267f480(void* self, uint32_t type);

// Host object holding the secondary data block.  src: reasoned name
struct Host {
    char pad00[0x22648];
    char* data;          // +0x22648
};

// Picks the object row for a requested type.  src: reasoned name
char* FUN_14265d730(Host* self, uint32_t type)
{
    if (type == 0x191)
        return DAT_14305c3a0;

    char* data = self->data;
    if (data != NULL)
        return data + 0x248;

    return FUN_14267f480(self, type);
}
}   // namespace f4m_14265d730

// 1.10.163: 0x14265d760
namespace f4m_14265d760 {
// Answers the block's secondary link.
void* FUN_14265d760(void** block)
{
    return block[1];
}
}   // namespace f4m_14265d760

// 1.10.163: 0x14265d770
namespace f4m_14265d770 {
// Answers the block's secondary link.
void* FUN_14265d770(void** block)
{
    return block[1];
}
}   // namespace f4m_14265d770

// 1.10.163: 0x14265d780
namespace f4m_14265d780 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



Object* FUN_14265d780(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u8;
	apThis->u8 = v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace f4m_14265d780

// 1.10.163: 0x14265d7a0
namespace f4m_14265d7a0 {
// Allocator slot bound to DAT_1465a34b8.  // src: RTTI (callback types)
typedef void* (*AllocFn)(size_t);
extern AllocFn DAT_1465a34b8;

// Allocates a fixed-size block through the global allocator slot.
void* FUN_14265d7a0()
{
    return DAT_1465a34b8(0x130);
}
}   // namespace f4m_14265d7a0
