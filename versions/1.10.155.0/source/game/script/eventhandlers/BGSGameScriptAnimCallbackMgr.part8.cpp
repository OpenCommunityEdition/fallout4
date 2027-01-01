#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include "BSFixedString.h"
#include <string.h>
#include <stddef.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x1412cf200
// BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>::BSScrapArray<BSTEventSource<BSAnimationGraphEvent> *>   bsscraparray.inl:23
namespace f4m_1412cf210 {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf210

// @f4 0x1412cf230
// BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>::BSTArray<BSTEventSource<BSAnimationGraphEvent> *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1412cf240 {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace f4m_1412cf240
