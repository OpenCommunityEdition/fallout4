#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x141bde4a0
// NiCollisionTraversals::Test_OBBvsTRI   nicollisiontraversals.cpp:1717
namespace f4m_141bde4b0 {
// src: PC_PDB_2019 0x141bde4b0 (declaration types; members are read and written at byte offsets)

bool NiCollisionData_TestOBBCollisions(uint8_t*, float, uint8_t*, uint8_t*, uint8_t*, int32_t, int32_t);
void NiCollisionData_CreateWorldVertices(uint64_t);
void NiCollisionData_UpdateWorldVertices(uint64_t);
void NiCollisionData_CreateOBB(uint8_t*, int32_t);

bool NiCollisionTraversals_Test_OBBvsTRI(float a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t t2;
    uint32_t t3;
    uint64_t t4;
    uint64_t t5;
    bool r6;
    t0 = *(uint64_t*)(a1 + 0x100);
    t1 = *(uint64_t*)(a2 + 0x100);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x60) == (uint64_t)0)) {
        NiCollisionData_CreateWorldVertices(t0);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x60) == (uint64_t)0)) {
        NiCollisionData_CreateWorldVertices(t1);
    }
    NiCollisionData_UpdateWorldVertices(t0);
    NiCollisionData_UpdateWorldVertices(t1);
    NiCollisionData_CreateOBB((uint8_t*)t0, (int32_t)*(uint32_t*)(a3 + 0x1c));
    NiCollisionData_CreateOBB((uint8_t*)t1, (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x1c));
    t2 = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x18);
    t3 = *(uint32_t*)(a3 + 0x18);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)a4 + 0x10);
    t5 = *(uint64_t*)(a3 + 0x10);
    r6 = NiCollisionData_TestOBBCollisions((uint8_t*)t0, a0, (uint8_t*)t1, (uint8_t*)t5, (uint8_t*)t4, (int32_t)t3, (int32_t)t2);
    return r6;
}
}   // namespace f4m_141bde4b0

// @f4 0x141bde640
// NiCollisionTraversals::Test_TRIvsTRI   nicollisiontraversals.cpp:1768
namespace f4m_141bde650 {
struct Arg1;
struct Type1_100;
struct Arg2;
struct Type3_100;

struct Arg1
{
	char pad00[0x100];
	Type1_100* p100;
};

struct Type1_100
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg2
{
	char pad00[0x100];
	Type3_100* p100;
};

struct Type3_100
{
	char pad00[0x60];
	unsigned __int64 u60;
};

void NiCollisionData_CreateWorldVertices(void*);
void NiCollisionData_UpdateWorldVertices(void*);
void NiCollisionUtils_TriTriTestIntersect(float, Arg1*, Arg2*, unsigned __int64);

void NiCollisionTraversals_Test_TRIvsTRI(float afArg0, Arg1* apArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	Type1_100* v0 = (Type1_100*)apArg1->p100;
	Type3_100* v1 = (Type3_100*)apArg2->p100;
	if (!apArg1->p100->u60)
	{
	NiCollisionData_CreateWorldVertices(v0);
	}
	if (!v1->u60)
	{
	NiCollisionData_CreateWorldVertices(v1);
	}
	NiCollisionData_UpdateWorldVertices(v0);
	NiCollisionData_UpdateWorldVertices(v1);
	NiCollisionUtils_TriTriTestIntersect(afArg0, apArg1, apArg2, auiArg3);
}
}   // namespace f4m_141bde650
