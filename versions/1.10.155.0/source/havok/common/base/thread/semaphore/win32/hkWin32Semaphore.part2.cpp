#include "f4_common.h"
#include <algorithm>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418e7280
// hkSemaphore::hkSemaphore   hkwin32semaphore.cpp:83
namespace f4m_1418e7290 {
// src: PC_PDB_2019 0x1418e7290
//
// hkSemaphore::hkSemaphore: a spin-counted semaphore is a Win32 semaphore with
// the requested counts and no name, so the handle is all it keeps.

extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreW(void* lpSemaphoreAttributes, long lInitialCount,
                                                               long lMaximumCount, const wchar_t* lpName);

class hkSemaphore
{
public:
	hkSemaphore(int initialCount, int maxCount, int numSpinIterations);

	void* m_semaphore;   // +0
};

hkSemaphore::hkSemaphore(int initialCount, int maxCount, int numSpinIterations)
{
	m_semaphore = CreateSemaphoreW(NULL, initialCount, maxCount, NULL);
}
}   // namespace f4m_1418e7290
