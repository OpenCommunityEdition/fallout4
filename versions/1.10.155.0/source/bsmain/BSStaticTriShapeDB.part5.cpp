#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <utility>
#include "BSReadWriteLock.h"
#include "Setting.h"

// @f4 0x141c814a0
// BSStaticTriShapeDB::CpuBuffer::~CpuBuffer   bsstatictrishapedb.cpp:63
namespace f4m_141c814b0 {
struct Part;
void BSStaticTriShapeDB_DecRef(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BSStaticTriShapeDB_CpuBuffer_dtor();
};

// Hands the part on when there is one.
void Owner::BSStaticTriShapeDB_CpuBuffer_dtor()
{
    if (part)
        BSStaticTriShapeDB_DecRef(part);
}
}   // namespace f4m_141c814b0
