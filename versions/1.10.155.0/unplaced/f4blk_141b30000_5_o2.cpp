#include "f4_common.h"
#include <stdint.h>
#include <math.h>


// 1.10.163: 0x141b35040
namespace f4m_141b35040 {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

// src: Windows import (timeGetTime); the time in milliseconds times 1000 (microseconds). Name unknown.
unsigned long long FUN_141b35040()
{
    return (unsigned long long)timeGetTime() * 1000;
}
}   // namespace f4m_141b35040

// 1.10.163: 0x141b35060
namespace f4m_141b35060 {
unsigned int FUN_141b35060(const unsigned char* buf, int pos, int count, bool signExtend) {
    unsigned int result = 0;
    unsigned int bit = 0;
    int i = 0;
    for (; i < count; ++i) {
        bit = (buf[pos / 8] >> (pos % 8)) & 1;
        ++pos;
        result |= bit << i;
    }
    if (signExtend && bit) {
        for (; i < 32; ++i) result |= 1 << i;
    }
    return result;
}
}   // namespace f4m_141b35060

// 1.10.163: 0x141b35120
namespace f4m_141b35120 {
// src: reasoned (layout from the disassembly; libpad device state)
struct PadState {
    unsigned char pad00[0xC];
    unsigned int mode;        // +0x0C
    unsigned char pad10[0x38];
    unsigned int field48;     // +0x48
    unsigned char pad4C[0x2364];
};

struct PadSlot {
    PadState state;           // +0x0000
    unsigned char report[8];  // +0x23B0
};

extern unsigned char DAT_145b5f1b0[];
extern unsigned char DAT_145b68090[];

extern "C" void FUN_141b351c0(PadState* state);

// src: PDB 1.10.155 (_libpadInitializeAllDevice)
extern "C" void _libpadInitializeAllDevice()
{
    unsigned char* p = DAT_145b5f1b0;
    do
    {
        PadSlot* slot = (PadSlot*)(p - offsetof(PadSlot, report));
        if (slot != 0)
        {
            int mode = slot->state.mode;
            slot->state.field48 = 9;
            if (mode != 0)
            switch (mode)
            {
            case 1:
                slot->report[0] = 0;
                slot->report[1] = 0;
                slot->report[2] = 0x40;
                break;
            case 2:
                slot->report[0] = 0x40;
                slot->report[1] = 0;
                slot->report[2] = 0;
                break;
            case 3:
                slot->report[0] = 0;
                slot->report[1] = 0x40;
                slot->report[2] = 0;
                break;
            case 4:
                slot->report[0] = 0x20;
                slot->report[1] = 0;
                slot->report[2] = 0x20;
                break;
            }
            FUN_141b351c0(&slot->state);
        }
        p += 0x23B8;
    } while ((intptr_t)p < (intptr_t)DAT_145b68090);
}
}   // namespace f4m_141b35120

// 1.10.163: 0x141b35280
namespace f4m_141b35280 {
extern "C" void FUN_141b35680(void* self);
extern "C" void FUN_141b351c0(void* self);

struct Obj_141b35280 {
    uint8_t unk00[0x48];
    uint32_t type;
};

extern "C" void FUN_141b35280(Obj_141b35280* self)
{
    if (self == nullptr) {
        return;
    }
    self->type = 9;
    FUN_141b35680(self);
    FUN_141b351c0(self);
}
}   // namespace f4m_141b35280

// 1.10.163: 0x141b35480
namespace f4m_141b35480 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x7];
    uint32_t unknown008;
    uint8_t unknown00c[0x23ac];
};

extern unsigned char DAT_145b5ce00[];
extern unsigned char DAT_145b65ce0[];

void* FUN_141b35480(uint32_t value)
{
    Entry* current = (Entry*)DAT_145b5ce00;
    Entry* end = (Entry*)DAT_145b65ce0;
    do
    {
        if (current->unknown000 != 0 && current->unknown008 == value)
            return current;
        ++current;
    } while ((intptr_t)current < (intptr_t)end);
    return NULL;
}
}   // namespace f4m_141b35480

// 1.10.163: 0x141b354b0
namespace f4m_141b354b0 {
// One record of the static table; the entries are 0x23B8 bytes apart.
// src: reasoned name
struct TableEntry
{
    unsigned char m_bEnabled;  // +0x0000
    char pad01[3];             // +0x0001
    int m_iId;                 // +0x0004
};

// The table's first and one-past-last entries.  src: reasoned name
extern "C" char DAT_145b5ce00[];
extern "C" char DAT_145b65ce0[];

// Finds the entry with the id, optionally only among the enabled ones.
// src: reasoned name
TableEntry* FUN_141b354b0(int aId, bool aOnlyEnabled)
{
    TableEntry* entry = (TableEntry*)DAT_145b5ce00;
    TableEntry* stop = (TableEntry*)DAT_145b65ce0;
    do
    {
        if (!(aOnlyEnabled && entry->m_bEnabled == 0) && entry->m_iId == aId)
            return entry;
    } while ((long long)(entry = (TableEntry*)((char*)entry + 0x23B8)) < (long long)stop);
    return NULL;
}
}   // namespace f4m_141b354b0

// 1.10.163: 0x141b354e0
namespace f4m_141b354e0 {
// src: reasoned color lookup
extern const unsigned char DAT_142e0ead0[][3];
int FUN_141b354e0(int kind, unsigned char* r, unsigned char* g, unsigned char* b)
{
  int i;
  switch (kind) {
  case 1: i = 0; break;
  case 2: i = 1; break;
  case 3: i = 2; break;
  case 4: i = 3; break;
  case 5: i = 4; break;
  default: return -1;
  }
  *r = DAT_142e0ead0[i][0];
  *g = DAT_142e0ead0[i][1];
  *b = DAT_142e0ead0[i][2];
  return 0;
}
}   // namespace f4m_141b354e0

// 1.10.163: 0x141b35540
namespace f4m_141b35540 {
extern "C" uint8_t FUN_141b35540(uint16_t a, uint16_t b)
{
    uint16_t v = 0x54c;
    uint8_t result = 0;
    if (v == a) {
        uint16_t w = 0xba0;
        uint8_t flag = 1;
        if (w == b) {
            result = flag;
        }
    }
    return result;
}
}   // namespace f4m_141b35540

// 1.10.163: 0x141b35570
namespace f4m_141b35570 {
struct FUN_141b35570_Slot
{
    int32_t id;
    uint8_t unk04[0x23b4];
};

extern FUN_141b35570_Slot DAT_145b5ce0c[4];

// Reasoned: whether any of the four slots has the id.
bool FUN_141b35570(int32_t id)
{
    for (int32_t i = 0; i < 4; ++i)
    {
        if (DAT_145b5ce0c[i].id == id)
            return true;
    }
    return false;
}
}   // namespace f4m_141b35570

// 1.10.163: 0x141b355a0
namespace f4m_141b355a0 {
bool FUN_141b355a0(uint16_t a, uint16_t b, int32_t c)
{
    bool result = false;
    if (0x54c == a)
    {
        if (0x5c4 == b || 0x9cc == b)
        {
            if (c >= 0x17)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_141b355a0

// 1.10.163: 0x141b355e0
namespace f4m_141b355e0 {
// Validates an id triple: the two leading words must equal fixed markers, the third must be
// at least 0x3000 and its high nibble must not be one of the reserved type codes.
bool FUN_141b355e0(unsigned short marker1, unsigned short marker2, unsigned short type)
{
    bool result = false;
    if (0x54C == marker1 && 0x9CC == marker2)
    {
        if (type < 0x3000)
            return false;
        switch (type & 0xF000)
        {
        case 0x3000:
        case 0x4000:
        case 0x5000:
        case 0x8000:
        case 0x9000:
            return false;
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_141b355e0

// 1.10.163: 0x141b35640
namespace f4m_141b35640 {
int32_t FUN_141b35640(int32_t value, int32_t lowerBound, int32_t upperBound, int32_t startValue, int32_t endValue)
{
    int32_t span = upperBound;
    int32_t one = 1;
    if (value < lowerBound)
        value = lowerBound;
    if (value > upperBound)
        value = upperBound;
    value -= lowerBound;
    int32_t delta = endValue - startValue;
    span -= lowerBound;
    if (span == 0)
        span = one;
    int32_t numerator = span / 2 + value * delta;
    return numerator / span + startValue;
}
}   // namespace f4m_141b35640

// 1.10.163: 0x141b35680
namespace f4m_141b35680 {
// FUN_141b35680 (116 bytes): sets a pair of adjacent fields on an object
// according to a small kind selector. No shared type in include/, so the
// layout is reconstructed locally (Q9 placeholder name, Q4 offsets).
typedef struct {
    unsigned char pad0[0xc];
    int  kind;
    unsigned char pad1[0x23a0];
} Obj;

unsigned int FUN_141b35680(Obj* obj)
{
    unsigned char* base = (unsigned char*)obj + 0x23b0;
    if (!obj || !obj->kind)
        return 0x8001002du;
    switch (obj->kind) {
        case 4:
            base[0] = 0x20; base[1] = 0;    base[2] = 0x20;
            break;
        case 3:
            base[0] = 0;    base[1] = 0x40; base[2] = 0;
            break;
        case 2:
            base[0] = 0x40; base[1] = 0;    base[2] = 0;
            break;
        case 1:
            base[0] = 0;    base[1] = 0;    base[2] = 0x40;
            break;
        default:
            return 0x80010002u;
    }
    return 0;
}
}   // namespace f4m_141b35680

// 1.10.163: 0x141b35700
namespace f4m_141b35700 {
extern uint32_t DAT_142e0eae0[256];

uint32_t FUN_141b35700(uint32_t crc, const uint8_t* data, int length)
{
    int remaining = length;
    const uint8_t* current = data;
    uint32_t result = crc;
    if (length > 0) {
        uint32_t* table = DAT_142e0eae0;
        do {
            uint64_t mixed = *current;
            uint32_t shifted = result;
            --remaining;
            mixed ^= shifted;
            shifted >>= 8;
            ++current;
            result = table[static_cast<uint8_t>(mixed)] ^ shifted;
        } while (remaining > 0);
    }
    return result;
}
}   // namespace f4m_141b35700

// 1.10.163: 0x141b35750
namespace f4m_141b35750 {
// The 256-entry CRC table.  src: reasoned name
extern "C" uint32_t DAT_142e0eae0[256];

// Updates the CRC over the byte range.  src: reasoned name
uint32_t FUN_141b35750(uint32_t crc, const uint8_t* data, int32_t count)
{
    while (count-- > 0)
    {
        crc = DAT_142e0eae0[(crc ^ *data++) & 0xff] ^ (crc >> 8);
    }
    return crc;
}
}   // namespace f4m_141b35750
