#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <float.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1406f32e0
// SandBoxTarget::LoadGame   bgsproceduresandbox.cpp:328
namespace f4m_1406f32f0 {
struct Object;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSLoadGameBuffer_LoadFormID(unsigned __int64, Object*);

void SandBoxTarget_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k4, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadFormID(auiArg1, apThis);
}
}   // namespace f4m_1406f32f0
