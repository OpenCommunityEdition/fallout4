#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include "BSFixedString.h"
#include <stddef.h>

// @f4 0x1427b7cf0
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BS
namespace f4m_1427b7d00 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1427b7d00
