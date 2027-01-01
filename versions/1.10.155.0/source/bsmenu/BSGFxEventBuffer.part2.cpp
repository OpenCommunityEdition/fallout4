#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14211cd90
// BSGFxEventBuffer::GetKeyEvent   bsgfxeventbuffer.cpp:24
namespace f4m_14211cda0 {
struct Entry_14211cda0
{
    uint32_t id;            // 0x00
    uint32_t pad04;
    uint32_t first;         // 0x08
    uint8_t flag;           // 0x0c
    char pad0d[3];
    uint32_t second;        // 0x10
    uint8_t mode;           // 0x14
    char pad15[3];
};

struct EntryTable_14211cda0
{
    uint32_t pad00;
    uint32_t count;         // 0x04
    char pad08[0x14 - 0x8];
    Entry_14211cda0 entries[32];    // 0x14

    Entry_14211cda0* BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, uint32_t second, uint8_t mode);
};

// Appends an entry; null when the table is full.
Entry_14211cda0* EntryTable_14211cda0::BSGFxEventBuffer_GetKeyEvent(uint32_t id, uint32_t first, uint8_t flag, uint32_t second, uint8_t mode)
{
    Entry_14211cda0* result = 0;
    if (count < 32)
    {
        entries[count].id = id;
        entries[count].first = first;
        entries[count].flag = flag;
        entries[count].second = second;
        entries[count].mode = mode;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211cda0

// @f4 0x14211ce10
// BSGFxEventBuffer::GetCharEvent   bsgfxeventbuffer.cpp:48
namespace f4m_14211ce20 {
// src: PC_PDB_2019 0x14211ce20 (declaration types; members are read and written at byte offsets)

struct Entry_14211ce20
{
    uint32_t unk0;
    uint32_t unk4;
    uint32_t value;
    uint8_t flag;
};

struct Owner_14211ce20
{
    uint8_t pad0[8];
    uint32_t count;
    uint8_t padC[0x314 - 0xC];
    Entry_14211ce20 entries[32];

    Entry_14211ce20* BSGFxEventBuffer_GetCharEvent(uint32_t value, uint8_t flag);
};

Entry_14211ce20* Owner_14211ce20::BSGFxEventBuffer_GetCharEvent(uint32_t value, uint8_t flag)
{
    Entry_14211ce20* result = 0;
    if (count < 32) {
        entries[count].value = value;
        entries[count].flag = flag;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211ce20

// @f4 0x14211ce60
// BSGFxEventBuffer::GetMouseEvent   bsgfxeventbuffer.cpp:73
namespace f4m_14211ce70 {
// src: PC_PDB_2019 0x14211ce70 (declaration types; members are read and written at byte offsets)

struct Entry_14211ce70
{
    int32_t a;
    uint32_t unk4;
    float x;
    float y;
    float z;
    uint32_t b;
    uint32_t c;
};

struct Owner_14211ce70
{
    uint8_t pad0[0xc];
    uint32_t count;
    uint8_t pad10[0x514 - 0x10];
    Entry_14211ce70 entries[16];

    Entry_14211ce70* BSGFxEventBuffer_GetMouseEvent(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6);
};

Entry_14211ce70* Owner_14211ce70::BSGFxEventBuffer_GetMouseEvent(int32_t a1, uint32_t a2, int32_t a3, int32_t a4, float a5, uint32_t a6)
{
    Entry_14211ce70* result = 0;
    if (count < 16) {
        entries[count].a = a1;
        entries[count].b = a2;
        entries[count].x = (float)a3;
        entries[count].y = (float)a4;
        entries[count].z = a5;
        entries[count].c = a6;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211ce70

// @f4 0x14211cf10
// BSGFxEventBuffer::GetGamePadAnalogEvent   bsgfxeventbuffer.cpp:99
namespace f4m_14211cf20 {
// src: PC_PDB_2019 0x14211cf20 (declaration types; members are read and written at byte offsets)

struct Entry_14211cf20
{
    uint32_t unk0;
    uint32_t unk4;
    int32_t a;
    uint32_t unkc;
    float x;
    float y;
};

struct Owner_14211cf20
{
    uint8_t pad0[0x10];
    uint32_t count;
    uint8_t pad14[0x6d4 - 0x14];
    Entry_14211cf20 entries[4];

    Entry_14211cf20* BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t a1, float a2, float a3);
};

Entry_14211cf20* Owner_14211cf20::BSGFxEventBuffer_GetGamePadAnalogEvent(int32_t a1, float a2, float a3)
{
    Entry_14211cf20* result = 0;
    if (count < 4) {
        entries[count].a = a1;
        entries[count].x = a2;
        entries[count].y = a3;
        result = &entries[count++];
    }
    return result;
}
}   // namespace f4m_14211cf20

// @f4 0x14211cf70
// BSGFxEventBuffer::ClearEventBuffers   bsgfxeventbuffer.cpp:118
namespace f4m_14211cf80 {
// The event queue's counters, cleared together before the queue is processed.  src: F4SE 0.6.23 (Hooks_Threads.cpp)
#pragma pack(push, 4)
struct EventQueueState {
    uint32_t unk00;
    uint64_t unk04;
    uint64_t unk0C;
};
#pragma pack(pop)

void ProcessEventQueue_Internal(EventQueueState* state)
{
    state->unk0C = 0;
    state->unk04 = 0;
}
}   // namespace f4m_14211cf80
