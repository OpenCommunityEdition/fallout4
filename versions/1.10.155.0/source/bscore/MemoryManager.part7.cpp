#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <malloc.h>
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <cctype>
#include <ctype.h>
#include <cstdint>

// @f4 0x141b0e350
// MemoryManager::CleanCompactingStore   memorymanager.cpp:712
namespace f4m_141b0e360 {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;  // per-thread flag

struct HeapImpl
{
	void CompactingStore_Store_FlushBatchDeallocates();
	void CompactingStore_Store_RequestDecommit(bool a_flag);
};

// src: reasoned - forwards to the implementation at +0x438; the second step only on threads with the flag set.
struct HeapWrapper
{
	void MemoryManager_CleanCompactingStore(bool a_flag);

	uint8_t   unk000[0x438];
	HeapImpl* impl;  // 438
};

void HeapWrapper::MemoryManager_CleanCompactingStore(bool a_flag)
{
	if (impl) {
		impl->CompactingStore_Store_FlushBatchDeallocates();
		if (ThreadLocalSettings_bAllowCleanCompactingStoreST)
			impl->CompactingStore_Store_RequestDecommit(a_flag);
	}
}
}   // namespace f4m_141b0e360
