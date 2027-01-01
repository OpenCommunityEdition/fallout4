#include "f4_common.h"
#include <bitset>
#include <type_traits>
#include <vector>
#include <atomic>
#include <utility>
#include <stdexcept>
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>


// 1.10.163: 0x142647040
namespace f4m_142647040 {
struct Obj { char m_pad[1]; };
Obj* FUN_142647040(Obj* self) { return (Obj*)((char*)self + 0xd2f4); }
}   // namespace f4m_142647040

// 1.10.163: 0x142647050
namespace f4m_142647050 {
struct Obj {
    char m_pad_0x0[0x244];
    int m_value;
};

int FUN_142647050(Obj* self) { return self->m_value; }
}   // namespace f4m_142647050

// 1.10.163: 0x142647060
namespace f4m_142647060 {
// Returns its argument unchanged.
void* FUN_142647060(void* object)
{
    return object;
}
}   // namespace f4m_142647060

// 1.10.163: 0x142647070
namespace f4m_142647070 {
// Returns its argument unchanged.
void* FUN_142647070(void* object)
{
    return object;
}
}   // namespace f4m_142647070

// 1.10.163: 0x142647350
namespace f4m_142647350 {
struct EntryVectorStorage
{
    const char* begin;
    const char* end;
    const char* storageEnd;
};

size_t FUN_142647350(const EntryVectorStorage* storage, size_t requestedCapacity)
{
    const size_t entrySize = 2688;
    const size_t maxCapacity = static_cast<size_t>(-1) / entrySize;
    size_t capacity = (storage->storageEnd - storage->begin) / static_cast<ptrdiff_t>(entrySize);
    const size_t half = capacity / 2;
    capacity = maxCapacity - half < capacity ? 0 : capacity + half;
    if (capacity < requestedCapacity)
        capacity = requestedCapacity;
    return capacity;
}
}   // namespace f4m_142647350

// 1.10.163: 0x1426473b0
namespace f4m_1426473b0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426473b0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426473b0

// 1.10.163: 0x1426473d0
namespace f4m_1426473d0 {
// Does nothing (an empty override or callback).
void FUN_1426473d0()
{
}
}   // namespace f4m_1426473d0
