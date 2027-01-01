#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1407238e0
// TESPatrolPackageData::TESPatrolPackageData   packagedatapatrol.cpp:43
namespace f4m_1407238f0 {
extern unsigned char DAT_142cfc340[];

uint64_t TESPatrolPackageData_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfc340);
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>((static_cast<uint16_t>(arg2) >> 8));
    return arg1;
}
}   // namespace f4m_1407238f0

// @f4 0x140723970
// TESPatrolPackageData::Compare   packagedatapatrol.cpp:67
namespace f4m_140723980 {
// src: PC_PDB_2019 0x140723980

class TESPackageData {
public:
    virtual void Dummy();
};

class TESPatrolPackageData : public TESPackageData {
public:
    bool bRepeatable;
    bool bStartAtNearestPoint;

    virtual bool Compare(TESPackageData* apCompare);
};

bool TESPatrolPackageData::Compare(TESPackageData* apCompare) {
    TESPatrolPackageData* pOther = dynamic_cast<TESPatrolPackageData*>(apCompare);
    if (!pOther)
        return true;
    if (bRepeatable != pOther->bRepeatable)
        return true;
    return bool(bStartAtNearestPoint != pOther->bStartAtNearestPoint);
}
}   // namespace f4m_140723980

// @f4 0x1407239e0
// TESPatrolPackageData::SaveGame   packagedatapatrol.cpp:128
namespace f4m_1407239f0 {
// A growable byte buffer.
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t capacity);

inline void WriteByte(ByteBuffer* buffer, uint8_t value) {
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}

struct BytePair {
    uint64_t unk00;
    uint8_t first;
    uint8_t second;
};

// Appends both bytes to the buffer.
void TESPatrolPackageData_SaveGame(const BytePair* pair, ByteBuffer* buffer) {
    WriteByte(buffer, pair->first);
    WriteByte(buffer, pair->second);
}
}   // namespace f4m_1407239f0
