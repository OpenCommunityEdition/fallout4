#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402abb10
// BGSEquipIndex::SaveGame   bgsequipindex.cpp:27
namespace f4m_1402abb20 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSEquipIndex_SaveGame(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1402abb20

// @f4 0x1402abb60
// BGSEquipIndex::LoadGame   bgsequipindex.cpp:34
namespace f4m_1402abb70 {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* destination, uint32_t byteCount, uint32_t elementSize);

// src: save-game callers pass a four-byte field to the buffer's LoadDataEndian routine.
void LoadFourByteField(uint32_t& field, BGSLoadGameBuffer* buffer)
{
    BGSLoadGameBuffer_LoadDataEndian(buffer, &field, sizeof(field), sizeof(field));
}
}   // namespace f4m_1402abb70
