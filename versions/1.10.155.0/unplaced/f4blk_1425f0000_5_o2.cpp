#include "f4_common.h"
#include <new>
#include <type_traits>
#include <vector>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include <stdexcept>


// 1.10.163: 0x1425f5f30
namespace f4m_1425f5f30 {
struct Element
{
    uint8_t unknown000[0xd468];
    long unknownd468;
    uint8_t unknownd46c[0x124];
};

struct Object
{
    uint8_t unknown000[0x1a5a0];
    uint64_t count;
    Element* elements;
    uint8_t unknown1a5b0[0x1c];
    long unknown1a5cc;
};

void FUN_1425f5f30(Object* object)
{
    InterlockedExchange(&object->unknown1a5cc, 1);
    for (uint64_t i = 0; i < object->count; ++i)
        InterlockedExchange(&object->elements[i].unknownd468, 1);
}
}   // namespace f4m_1425f5f30

// 1.10.163: 0x1425f5f80
namespace f4m_1425f5f80 {
// Reasoned: sets the busy flag at 0xd468; returns the previous value.
struct FUN_1425f5f80_Object
{
    long FUN_1425f5f80();

    uint8_t       unk0000[0xd468];
    volatile long busy; // 0xd468
};

long FUN_1425f5f80_Object::FUN_1425f5f80()
{
    return _InterlockedExchange(&busy, 1);
}
}   // namespace f4m_1425f5f80

// 1.10.163: 0x1425f5f90
namespace f4m_1425f5f90 {
void FUN_1425ddfe0();

void FUN_1425f5f90(void)
{
    FUN_1425ddfe0();
    return;
}
}   // namespace f4m_1425f5f90

// 1.10.163: 0x1425f5fa0
namespace f4m_1425f5fa0 {
void FUN_1425ddfe0();

void FUN_1425f5fa0(void)
{
    FUN_1425ddfe0();
    return;
}
}   // namespace f4m_1425f5fa0

// 1.10.163: 0x1425f5fb0
namespace f4m_1425f5fb0 {
// Reasoned: swaps two (first, second) pairs.
struct FUN_1425f5fb0_Pair
{
    void FUN_1425f5fb0(FUN_1425f5fb0_Pair* other);
    void* first;
    void* second;
};

void FUN_1425f5fb0_Pair::FUN_1425f5fb0(FUN_1425f5fb0_Pair* other)
{
    if (this != other)
    {
        std::swap(second, other->second);
        std::swap(first, other->first);
    }
}
}   // namespace f4m_1425f5fb0

// 1.10.163: 0x1425f5fe0
namespace f4m_1425f5fe0 {
// A vector of 32-bit values whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook_1425f6050)(unsigned long long a_size);
extern AllocateHook_1425f6050 DAT_1465a34b8;

struct DwordVector_1425f5fe0
{
	unsigned int* m_first;
	unsigned int* m_last;
	unsigned int* m_end;

	bool FUN_1425f5fe0(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity values (the vector starts empty); false when the capacity is zero.
bool DwordVector_1425f5fe0::FUN_1425f5fe0(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x3fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<unsigned int*>(DAT_1465a34b8(a_capacity * sizeof(unsigned int)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace f4m_1425f5fe0
