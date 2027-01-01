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

// @f4 0x1418e72b0
// hkSemaphore::~hkSemaphore   hkwin32semaphore.cpp:103
namespace f4m_1418e72c0 {
// src: PC_PDB_2019 0x1418e72c0

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

class hkSemaphore
{
public:
    ~hkSemaphore();

private:
    void* m_handle;
};

hkSemaphore::~hkSemaphore()
{
    CloseHandle(m_handle);
}
}   // namespace f4m_1418e72c0

// @f4 0x1418e72c0
// hkSemaphore::acquire   hkwin32semaphore.cpp:108
namespace f4m_1418e72d0 {
void hkSemaphore_acquire(void** handleHolder)
{
    WaitForSingleObject(*handleHolder, INFINITE);
}
}   // namespace f4m_1418e72d0

// @f4 0x1418e72e0
// hkSemaphore::release   hkwin32semaphore.cpp:119
namespace f4m_1418e72f0 {
// src: PC_PDB_2019 0x1418e72f0
// hkSemaphore::release

extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

class hkSemaphore
{
public:
    void release(int count);

private:
    void* m_semaphore;      // 0x00
};

void hkSemaphore::release(int count)
{
    ReleaseSemaphore(m_semaphore, count, 0);
}
}   // namespace f4m_1418e72f0

// @f4 0x1418e7300
// hkSemaphore::acquire   hkwin32semaphore.cpp:128
namespace f4m_1418e7310 {
void hkSemaphore_acquire();

void hkSemaphore_acquire_2(void)
{
    hkSemaphore_acquire();
    return;
}
}   // namespace f4m_1418e7310

// @f4 0x1418e7310
// hkSemaphore::release   hkwin32semaphore.cpp:134
namespace f4m_1418e7320 {
void hkSemaphore_release();

void hkSemaphore_release_2(void)
{
    hkSemaphore_release();
    return;
}
}   // namespace f4m_1418e7320
