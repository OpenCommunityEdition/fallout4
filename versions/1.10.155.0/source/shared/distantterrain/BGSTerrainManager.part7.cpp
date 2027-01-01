#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <limits.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x1407c2300
// BGSTerrainManager::UpdateMultiBoundVisibility   bgsterrainmanager.cpp:647
namespace f4m_1407c2310 {
struct Object;
struct Localm1a8;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm1a8
{
	char pad00[0x18];
	Arg1* p18;
	char pad20[0x180];
};

struct Member160_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	Member160_Arg1 k160;
};

unsigned char BSPreCulledObjects_QEnabled();
void BSCullingProcess_ctor(void*, unsigned int);
void NiCullingProcess_SetFrustum(void*, void*);
void BGSTerrainChunk_UpdateMultiBoundVisibility(Arg1*, void*);
void BGSDistantObjectBlock_UpdateMultiBoundVisibility(Arg1*, void*);
void BSCullingProcess_dtor(void*);

void BGSTerrainManager_UpdateMultiBoundVisibility(Object* apThis, Arg1* apArg1)
{
	Localm1a8 kLocalm1a8;
	unsigned char r0 = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)r0)
	{
	if (apThis->u10)
	{
	BSCullingProcess_ctor(&kLocalm1a8, 0);
	kLocalm1a8.p18 = apArg1;
	NiCullingProcess_SetFrustum(&kLocalm1a8, &apArg1->k160);
	BGSTerrainChunk_UpdateMultiBoundVisibility(apArg1, &kLocalm1a8);
	BGSDistantObjectBlock_UpdateMultiBoundVisibility(apArg1, &kLocalm1a8);
	BSCullingProcess_dtor(&kLocalm1a8);
	}
	}
}
}   // namespace f4m_1407c2310

// @f4 0x1407c2dd0
// BGSTerrainManager::QNodeIsFromBuffer   bgsterrainmanager.cpp:959
namespace f4m_1407c2de0 {
struct Object
{
    uint8_t unknown000[0xb8];
    uint64_t lower;
    uint8_t unknown0c0[0x8];
    uint64_t upper;
};

bool BGSTerrainManager_QNodeIsFromBuffer(const Object* object, uint64_t value)
{
    if (value >= object->lower && value < object->upper)
        return true;
    return false;
}
}   // namespace f4m_1407c2de0
