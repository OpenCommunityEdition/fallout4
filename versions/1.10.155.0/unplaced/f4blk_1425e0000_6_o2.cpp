#include "f4_common.h"
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>
#define _VARIADIC_MAX 10

// 1.10.163: 0x1425e6d10
namespace f4m_1425e6d10 {
struct Object
{
    void* buffer;
};

extern void* (*DAT_1466a3990)(uint64_t size);
extern void FUN_14263fdf0(void* buffer);

Object* FUN_1425e6d10(Object* object)
{
    object->buffer = 0;
    void* buffer = DAT_1466a3990(0x110);
    object->buffer = buffer;
    FUN_14263fdf0(buffer);
    return object;
}
}   // namespace f4m_1425e6d10

// 1.10.163: 0x1425e6d40
namespace f4m_1425e6d40 {
struct Object
{
    void* buffer;
};

extern void* (*DAT_1466a3990)(uint64_t size);
extern void FUN_142641e00(void* buffer);

Object* FUN_1425e6d40(Object* object)
{
    object->buffer = 0;
    void* buffer = DAT_1466a3990(0x110);
    object->buffer = buffer;
    FUN_142641e00(buffer);
    return object;
}
}   // namespace f4m_1425e6d40

// 1.10.163: 0x1425e6d70
namespace f4m_1425e6d70 {
struct Object
{
    void* buffer;
};

extern void* (*DAT_1466a3990)(uint64_t size);
extern void FUN_142641bb0(void* buffer);

Object* FUN_1425e6d70(Object* object)
{
    object->buffer = 0;
    void* buffer = DAT_1466a3990(0x110);
    object->buffer = buffer;
    FUN_142641bb0(buffer);
    return object;
}
}   // namespace f4m_1425e6d70

// 1.10.163: 0x1425e6db0
namespace f4m_1425e6db0 {
extern void (*DAT_1466a3998)(void* object);  // the registered release function

// Releases the object the holder points to through the registered function DAT_1466a3998.
void FUN_1425e6db0(void** holder)
{
    DAT_1466a3998(*holder);
}
}   // namespace f4m_1425e6db0

// 1.10.163: 0x1425e6dc0
namespace f4m_1425e6dc0 {
extern void (*DAT_1466a3998)(void* handle); // an imported function, called through its pointer

// Reasoned: releases the handle this wrapper holds.
struct FUN_1425e6dc0_Wrapper
{
    void* handle;
    void FUN_1425e6dc0();
};

void FUN_1425e6dc0_Wrapper::FUN_1425e6dc0()
{
    DAT_1466a3998(handle);
}
}   // namespace f4m_1425e6dc0

// 1.10.163: 0x1425e6dd0
namespace f4m_1425e6dd0 {
void FUN_14263fe60(void*);

void FUN_1425e6dd0(void* apArg1)
{
    FUN_14263fe60(*(void**)apArg1);
}
}   // namespace f4m_1425e6dd0

// 1.10.163: 0x1425e6de0
namespace f4m_1425e6de0 {
void FUN_142641e60(void*);

void FUN_1425e6de0(void* apArg1)
{
    FUN_142641e60(*(void**)apArg1);
}
}   // namespace f4m_1425e6de0

// 1.10.163: 0x1425e6df0
namespace f4m_1425e6df0 {
void FUN_14263fe60(void*);

void FUN_1425e6df0(void* apArg1)
{
    FUN_14263fe60(*(void**)apArg1);
}
}   // namespace f4m_1425e6df0

// 1.10.163: 0x1425e6e00
namespace f4m_1425e6e00 {
// A callback slot whose function pointer sits at +0x0.
struct Callback_1425e6e00
{
	void (*m_function)(void* a_argument);  // 00

	void FUN_1425e6e00(void* a_argument);
};

// Calls the stored function with the argument.
void Callback_1425e6e00::FUN_1425e6e00(void* a_argument)
{
	m_function(a_argument);
}
}   // namespace f4m_1425e6e00
