#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <vector>


// 1.10.163: 0x1425f89d0
namespace f4m_1425f89d0 {
// src: reasoned name

extern unsigned char DAT_14304ca90[];

void* FUN_1425f89d0()
{
    return DAT_14304ca90;
}
}   // namespace f4m_1425f89d0

// 1.10.163: 0x1425f89e0
namespace f4m_1425f89e0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1425f89e0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1425f89e0

// 1.10.163: 0x1425f89f0
namespace f4m_1425f89f0 {
// Does nothing (an empty override or callback).
void FUN_1425f89f0()
{
}
}   // namespace f4m_1425f89f0

// 1.10.163: 0x1425f8a00
namespace f4m_1425f8a00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1425f8a00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1425f8a00

// 1.10.163: 0x1425f8a10
namespace f4m_1425f8a10 {
struct Arg1;
struct Object;

struct Arg1
{
	int u0;
};

struct Object
{
	unsigned __int64 u0;
};



Object* FUN_1425f8a10(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1425f8a10

// 1.10.163: 0x1425f8a20
namespace f4m_1425f8a20 {
// Reasoned: a duration in milliseconds, built from minutes.
struct FUN_1425f8a20_Duration
{
    FUN_1425f8a20_Duration* FUN_1425f8a20(const int32_t& minutes);
    int64_t milliseconds;
};

FUN_1425f8a20_Duration* FUN_1425f8a20_Duration::FUN_1425f8a20(const int32_t& minutes)
{
    milliseconds = (int64_t)minutes * 60000;
    return this;
}
}   // namespace f4m_1425f8a20

// 1.10.163: 0x1425f8a40
namespace f4m_1425f8a40 {
struct Object_1425f8a40
{
    Object_1425f8a40& FUN_1425f8a40(const Object_1425f8a40& other);

    void* value; // 0x00
};

// Assignment.
Object_1425f8a40& Object_1425f8a40::FUN_1425f8a40(const Object_1425f8a40& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1425f8a40
