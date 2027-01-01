#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>


// 1.10.163: 0x1425ad110
namespace f4m_1425ad110 {
extern "C" int FUN_14259b780(void* a, void* b);
extern "C" void* DAT_1438b09f0;

extern "C" uint8_t* FUN_1425ad110(uint8_t* self, void* arg)
{
    uint8_t idx = 0;
    void** table = &DAT_1438b09f0;
    while (idx < 8) {
        if (FUN_14259b780(table[idx], arg) != 0) {
            *self = idx;
            return self;
        }
        ++idx;
    }
    *self = 8;
    return self;
}
}   // namespace f4m_1425ad110

// 1.10.163: 0x1425ad180
namespace f4m_1425ad180 {
// Stand-in for a byte-valued flag object; include/ does not define it yet.
struct OwnedFlagBlock {
    uint8_t value;
};

OwnedFlagBlock* FUN_1425ad180(OwnedFlagBlock* self, uint8_t value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_1425ad180

// 1.10.163: 0x1425ad190
namespace f4m_1425ad190 {
extern uint64_t DAT_1438b09f0[];

uint64_t FUN_1425ad190(uint8_t value)
{
    uint8_t fallback = 8;
    uint8_t* selected = value > 8 ? &fallback : &value;
    return DAT_1438b09f0[*selected];
}
}   // namespace f4m_1425ad190

// 1.10.163: 0x1425ad1c0
namespace f4m_1425ad1c0 {
extern const char* DAT_1438b09f0[];

// src: PDB 1.10.155 0x1425ad1c0
namespace bnet {
class Gateway {
public:
    const char* Name() const;
private:
    unsigned char status;
};
}

const char* bnet::Gateway::Name() const {
    unsigned char value = status;
    unsigned char fallback = 8;
    const unsigned char* chosen = (value > 8) ? &fallback : &value;
    return DAT_1438b09f0[*chosen];
}
}   // namespace f4m_1425ad1c0

// 1.10.163: 0x1425ad1f0
namespace f4m_1425ad1f0 {
extern void* DAT_1438b09f0[8];
extern int FUN_14259b780(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1425ad1f0 {
public:
    uint8_t FUN_1425ad1f0();
};

uint8_t Cls1425ad1f0::FUN_1425ad1f0()
{
    for (uint8_t i = 0; i < 8; ++i) {
        if (FUN_14259b780(DAT_1438b09f0[i], this) != 0) {
            return i;
        }
    }
    return 8;
}
}   // namespace f4m_1425ad1f0

// 1.10.163: 0x1425ad250
namespace f4m_1425ad250 {
extern uint64_t DAT_1438b0a90[];

uint64_t FUN_1425ad250(uint8_t* value)
{
    uint8_t fallback = 8;
    uint8_t* selected = *value <= 8 ? value : &fallback;
    return DAT_1438b0a90[*selected];
}
}   // namespace f4m_1425ad250

// 1.10.163: 0x1425ad270
namespace f4m_1425ad270 {
extern uint64_t DAT_1438b0a40[];

uint64_t FUN_1425ad270(uint8_t* value)
{
    uint8_t fallback = 8;
    uint8_t* selected = *value <= 8 ? value : &fallback;
    return DAT_1438b0a40[*selected];
}
}   // namespace f4m_1425ad270

// 1.10.163: 0x1425ad290
namespace f4m_1425ad290 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned char u4;
};

struct Arg1
{
	unsigned int u0;
};



Object* FUN_1425ad290(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1425ad290

// 1.10.163: 0x1425ad2a0
namespace f4m_1425ad2a0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned char u4;
};

struct Arg1
{
	unsigned int u0;
};



Object* FUN_1425ad2a0(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1425ad2a0

// 1.10.163: 0x1425ad2b0
namespace f4m_1425ad2b0 {
// A 32-bit value.
struct Value_1425ad2b0
{
	unsigned int m_value;  // 00

	Value_1425ad2b0(const Value_1425ad2b0& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value_1425ad2b0* FUN_1425ad2b0(void* a_where, const Value_1425ad2b0& a_value)
{
	return new (a_where) Value_1425ad2b0(a_value);
}
}   // namespace f4m_1425ad2b0

// 1.10.163: 0x1425ad2c0
namespace f4m_1425ad2c0 {
// A 32-bit value.
struct Value_1425ad2c0
{
	unsigned int m_value;  // 00

	Value_1425ad2c0(const Value_1425ad2c0& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value_1425ad2c0* FUN_1425ad2c0(void* a_where, const Value_1425ad2c0& a_value)
{
	return new (a_where) Value_1425ad2c0(a_value);
}
}   // namespace f4m_1425ad2c0

// 1.10.163: 0x1425ad2d0
namespace f4m_1425ad2d0 {
void* FUN_1425ad2d0(void* value)
{
    return value;
}
}   // namespace f4m_1425ad2d0

// 1.10.163: 0x1425ad2e0
namespace f4m_1425ad2e0 {
// Returns its argument unchanged.
void* FUN_1425ad2e0(void* object)
{
    return object;
}
}   // namespace f4m_1425ad2e0

// 1.10.163: 0x1425ad2f0
namespace f4m_1425ad2f0 {
struct Object_1425ad2f0
{
    Object_1425ad2f0* FUN_1425ad2f0();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1425ad2f0* Object_1425ad2f0::FUN_1425ad2f0()
{
    value = 0;
    return this;
}
}   // namespace f4m_1425ad2f0

// 1.10.163: 0x1425ad300
namespace f4m_1425ad300 {
struct Object_1425ad300
{
    Object_1425ad300* FUN_1425ad300();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1425ad300* Object_1425ad300::FUN_1425ad300()
{
    value = 0;
    return this;
}
}   // namespace f4m_1425ad300

// 1.10.163: 0x1425ad480
namespace f4m_1425ad480 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1425ad480;

struct Object_1425ad480
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x107];
    void* m118; // +0x118
    unsigned char m120; // +0x120
    uint8_t pad121[0xff];
    unsigned short m220; // +0x220
    uint8_t pad222[0x6];
    unsigned char m228; // +0x228
};


Object_1425ad480* FUN_1425ad480(Object_1425ad480* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m118 = 0;
    apArg1->m120 = 0;
    apArg1->m220 = 0;
    apArg1->m228 = 0;
    return apArg1;
}
}   // namespace f4m_1425ad480

// 1.10.163: 0x1425ad520
namespace f4m_1425ad520 {
extern char DAT_1430427e8[];
extern char DAT_1430427f8[];
unsigned __int64 FUN_14259b8b0(unsigned __int64, void*);

unsigned char FUN_1425ad520(unsigned __int64 auiArg0)
{
	unsigned __int64 r0 = FUN_14259b8b0(auiArg0, DAT_1430427e8);
	if (!r0)
	{
	unsigned __int64 r1 = FUN_14259b8b0(auiArg0, DAT_1430427f8);
	if (!r1)
	{
	return (unsigned char)r1;
	}
	}
	return 1;
}
}   // namespace f4m_1425ad520
