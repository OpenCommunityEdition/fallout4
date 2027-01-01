#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <stdio.h>
#include <limits.h>

// @f4 0x140019760
// RangeFollowerInfo::LoadGame   bgsprocedurerange.cpp:2072
namespace f4m_140019760 {
void AITimeStamp_LoadGame(void*, void*);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void RangeFollowerInfo_LoadGame(int* self, void* arg2)
{
    AITimeStamp_LoadGame(self, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 1, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 2, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 3, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, self + 4, 4, 4);
}
}   // namespace f4m_140019760
