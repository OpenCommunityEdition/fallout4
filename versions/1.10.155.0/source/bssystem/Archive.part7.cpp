#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <io.h>
#include <atomic>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141b5d670
// Archive::FindFile   archive.cpp:2131
namespace f4m_141b5d680 {
struct Arg3;

struct Arg3
{
	unsigned __int64 u0;
};

unsigned char Archive_FindDirectory(unsigned __int64, unsigned __int64, Arg3*, unsigned __int64);
unsigned char Archive_FindFileInDirectory(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned char Archive_FindFile(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	unsigned char r0 = Archive_FindDirectory(auiArg0, auiArg1, apArg3, auiArg5);
	unsigned __int64 v0;
	v0 = r0;
	if ((unsigned char)r0)
	{
	unsigned char r1 = Archive_FindFileInDirectory(auiArg0, apArg3->u0, auiArg2, auiArg4, auiArg5, 0);
	if ((unsigned char)r1)
	{
	return 1;
	}
	v0 = r1;
	}
	return 0;
}
}   // namespace f4m_141b5d680
