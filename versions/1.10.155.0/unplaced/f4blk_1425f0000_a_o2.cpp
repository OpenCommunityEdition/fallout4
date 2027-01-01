#include "f4_common.h"
#include <new>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>


// 1.10.163: 0x1425fa760
namespace f4m_1425fa760 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 64;
    }

    void FUN_1425fa760(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[65];
};

void FixedString::FUN_1425fa760(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1425fa760

// 1.10.163: 0x1425fada0
namespace f4m_1425fada0 {
extern int64_t DAT_1438b6b38;

struct FUN_1425fada0_Seconds
{
    FUN_1425fada0_Seconds() {}
    FUN_1425fada0_Seconds(const FUN_1425fada0_Seconds& o) : value(o.value) {}
    double value;
};

// Reasoned: the elapsed time in seconds (milliseconds / 1000).
struct FUN_1425fada0_Clock
{
    FUN_1425fada0_Seconds FUN_1425fada0() const;
};

FUN_1425fada0_Seconds FUN_1425fada0_Clock::FUN_1425fada0() const
{
    int64_t perSecond = 1000;
    FUN_1425fada0_Seconds s;
    s.value = (double)DAT_1438b6b38 / (double)perSecond;
    return s;
}
}   // namespace f4m_1425fada0

// 1.10.163: 0x1425fadd0
namespace f4m_1425fadd0 {
struct Obj {
    char m_pad_0x0[0x350];
    int m_value;
};

int FUN_1425fadd0(Obj* self) { return self->m_value; }
}   // namespace f4m_1425fadd0

// 1.10.163: 0x1425fade0
namespace f4m_1425fade0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fade0(Obj* self) { return (Obj*)((char*)self + 0xe8); }
}   // namespace f4m_1425fade0

// 1.10.163: 0x1425fadf0
namespace f4m_1425fadf0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425fadf0(Obj* self) { return (Obj*)((char*)self + 0xe8); }
}   // namespace f4m_1425fadf0

// 1.10.163: 0x1425fae00
namespace f4m_1425fae00 {
// FUN_1425fae00: whether the 64-bit count at +0x1D8 is above zero.
// src: reasoned (name unknown)
struct Object_1425fae00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t count;  // 1D8

    bool FUN_1425fae00();
};

bool Object_1425fae00::FUN_1425fae00()
{
    return count > 0;
}
}   // namespace f4m_1425fae00
