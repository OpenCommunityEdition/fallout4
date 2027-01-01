#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>
#include <stddef.h>
#include <cstring>
#include <windows.h>
#include "MemoryManager.h"
#include <stdarg.h>
#include "BSTArray.h"

// @f4 0x142115ef0
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData *,BSResource::EntryDBTraits<ScaleformFile::DBTraits,BSResource::EntryDB<
namespace f4m_142115f00 {
void BSTLocklessQueue_ObjQueueBase_ctor(void*);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apArg1)
{
    BSTLocklessQueue_ObjQueueBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_142115f00
