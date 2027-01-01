#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141fb1530
// hclTransformSetUsageTracker::flagAllTransformsRead   hcltransformsetusagetracker.cpp:66
namespace f4m_141fb1540 {
class hkBitField
{
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
    void set(int bit) { m_words[bit >> 5] |= _rotl(1u, bit); }
    bool get(int bit) const { return ((m_words[bit >> 5] >> (bit & 31)) & 1) != 0; }
};
class hclTransformSetUsage
{
public:
    enum Component { TRANSFORM, INVERSE_TRANSPOSE };
    struct TransformTracker
    {
        hkBitField m_read, m_readBeforeWrite, m_written;
    };
};
class hclClothData;
class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_componentTrackers[2];
    };
    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers> m_transformSetTransformUsage;
    void flagAllTransformsRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component);
};
// src: PC_PDB_2019 0x141fb1540
void hclTransformSetUsageTracker::flagAllTransformsRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component)
{
    hclTransformSetUsage::TransformTracker& tracker = m_transformSetTransformUsage[transformSetIndex].m_componentTrackers[component];
    const int count = tracker.m_readBeforeWrite.m_numBits;
    int i = 0;
    unsigned int mask = 1;
    for (; i < count; ++i, mask = _rotl(mask, 1))
    {
        tracker.m_read.m_words[i >> 5] |= mask;
        if (!tracker.m_written.get(i))
            tracker.m_readBeforeWrite.m_words[i >> 5] |= mask;
    }
}


}   // namespace f4m_141fb1540

// @f4 0x141fb15d0
// hclTransformSetUsageTracker::flagAllTransformsWritten   hcltransformsetusagetracker.cpp:82
namespace f4m_141fb15e0 {
struct Cell_141fb15e0
{
    char pad00[0x30];
    uint32_t* data;     // 0x30
    int count;          // 0x38
    char pad3c[0x48 - 0x3c];
};

struct Grid_141fb15e0
{
    void hclTransformSetUsageTracker_flagAllTransformsWritten(int a, int b);

    char pad00[8];
    Cell_141fb15e0* cells;  // 0x08
};

void Grid_141fb15e0::hclTransformSetUsageTracker_flagAllTransformsWritten(int a, int b)
{
    Cell_141fb15e0* cell = &cells[(int64_t)b + (int64_t)a * 2];
    uint32_t* p = cell->data;
    int n = cell->count;
    while (--n >= 0)
        *p++ = 0xFFFFFFFF;
}
}   // namespace f4m_141fb15e0

// @f4 0x141fb1610
// hclTransformSetUsageTracker::flagTransformRead   hcltransformsetusagetracker.cpp:89
namespace f4m_141fb1620 {
// Stand-in layout for the owning table: entries follow a pointer at +0x08.
struct BitTableEntry {
    uint32_t* bitsA;     // +0x00
    uint8_t   unk08[0x10];
    uint32_t* bitsB;     // +0x18
    uint8_t   unk20[0x10];
    uint32_t* bitsC;     // +0x30
    uint8_t   unk38[0x10];
};

class BitTableHolder {
public:
    uint8_t        unk00[8];
    BitTableEntry* entries;   // +0x08

    void hclTransformSetUsageTracker_flagTransformRead(int x, int bit, int y);
};

void BitTableHolder::hclTransformSetUsageTracker_flagTransformRead(int x, int bit, int y)
{
    long long idx = (long long)y + 2 * (long long)x;
    BitTableEntry* e = &entries[idx];
    long long word = (long long)bit >> 5;
    uint32_t mask = 1u << (bit & 31);
    e->bitsA[word] |= mask;
    if (!((e->bitsC[word] >> (bit & 31)) & 1)) {
        e->bitsB[word] |= mask;
    }
}
}   // namespace f4m_141fb1620

// @f4 0x141fb1670
// hclTransformSetUsageTracker::flagTransformWritten   hcltransformsetusagetracker.cpp:100
namespace f4m_141fb1680 {
void hclTransformSetUsageTracker_flagTransformWritten(int64_t argument1,int argument2,int argument3,int argument4)
{
  uint32_t *value1;

  value1 = (uint32_t *)(*(int64_t *)
                      (*(int64_t *)(argument1 + 8) + 0x30 +
                       ((int64_t)argument4 + (int64_t)argument2 * 2) * 0x48) +
                      ((int64_t)argument3 >> 5) * 4);
  *value1 = *value1 | 1 << (argument3 & 0x1f);
  return;
}
}   // namespace f4m_141fb1680

// @f4 0x141fb16b0
// hclTransformSetUsageTracker::getClothData   hcltransformsetusagetracker.cpp:61
namespace f4m_141fb16c0 {
__int64 hclTransformSetUsageTracker_getClothData(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141fb16c0

// @f4 0x141fb18c0
// hclTransformSetUsageTracker::getTransformSetUsageResult   hcltransformsetusagetracker.cpp:163
namespace f4m_141fb18d0 {
// src: PC_PDB_2019 0x141fb18d0

template <typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_storage;  // 0x00
    int m_numBits;    // 0x10

    hkBitFieldStorage& operator=(hkBitFieldStorage const& other);
};

typedef hkBitFieldStorage< hkArray<unsigned int, hkContainerHeapAllocator> > BitStorage;

struct hclTransformSetUsage
{
    enum Component
    {
        COMPONENT_0 = 0,
        COMPONENT_1 = 1
    };

    struct TransformTracker
    {
        BitStorage m_read;             // 0x00
        BitStorage m_readBeforeWrite;  // 0x18
        BitStorage m_written;          // 0x30
    }; // 0x48

    unsigned char m_perComponentFlags[2];                                                 // 0x00
    char m_pad02[6];                                                                      // 0x02
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;  // 0x08
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2]; // 0x00..0x90
    }; // 0x90

protected:
    const void* m_clothData;                                                                    // 0x00
    hkArray<ComponentTransformTrackers, hkContainerHeapAllocator> m_transformSetTransformUsage;  // 0x08

    hkBool isRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    hkBool isWritten(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    hkBool isReadBeforeWrite(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;

    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& transformSetUsageOut) const;
};

namespace hclTransformSetUsageTracker_isFullyWritten
{
    struct Tracker
    {
        hkBool isWrittenBeforeRead(unsigned int transformSetIndex, hclTransformSetUsage::Component component) const;
    };
}

void hclTransformSetUsageTracker::getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& transformSetUsageOut) const
{
    for (int component = 0; component < 2; ++component)
    {
        hclTransformSetUsage::Component which = (hclTransformSetUsage::Component)component;

        unsigned char flags = 0;
        if (isRead(transformSetIndex, which))
            flags |= 1;
        if (isWritten(transformSetIndex, which))
            flags |= 2;
        if (isReadBeforeWrite(transformSetIndex, which))
            flags |= 8;
        if (((const hclTransformSetUsageTracker_isFullyWritten::Tracker*)this)->isWrittenBeforeRead(transformSetIndex, which))
            flags |= 4;

        transformSetUsageOut.m_perComponentFlags[component] = flags;

        const hclTransformSetUsage::TransformTracker& src =
            m_transformSetTransformUsage[transformSetIndex].m_trackers[component];
        hclTransformSetUsage::TransformTracker& dst = transformSetUsageOut.m_perComponentTransformTrackers[component];

        dst.m_read = src.m_read;
        dst.m_readBeforeWrite = src.m_readBeforeWrite;
        dst.m_written = src.m_written;
    }
}
}   // namespace f4m_141fb18d0

// @f4 0x141fb19f0
// hclTransformSetUsageTracker::isRead   hcltransformsetusagetracker.cpp:107
namespace f4m_141fb1a00 {
// hclTransformSetUsageTracker_isRead: reports whether any bit is set in the bit set for (a_row, a_column) (two
// columns per row).

struct AnyResult
{
    bool any;
};

struct BitSetEntry
{
    unsigned int* bits;
    unsigned char pad08[0x8];
    int bitCount;
    unsigned char pad14[0x34];
};

struct BitSetGrid
{
    AnyResult hclTransformSetUsageTracker_isRead(int a_row, int a_column) const;

    void* unk00;
    BitSetEntry (*entries)[2];
};

AnyResult BitSetGrid::hclTransformSetUsageTracker_isRead(int a_row, int a_column) const
{
    AnyResult result;
    const BitSetEntry& entry = entries[a_row][a_column];
    for (int i = 0; i < entry.bitCount; ++i) {
        if ((entry.bits[i >> 5] >> (i & 0x1f)) & 1) {
            result.any = true;
            return result;
        }
    }
    result.any = false;
    return result;
}
}   // namespace f4m_141fb1a00

// @f4 0x141fb1a60
// hclTransformSetUsageTracker::isReadBeforeWrite   hcltransformsetusagetracker.cpp:121
namespace f4m_141fb1a70 {
struct Sub48 {
    uint8_t unk00[0x18];
    uint32_t* bits;
    uint8_t unk20[0x08];
    int32_t bitCount;
    uint8_t unk2C[0x1C];
};

struct Obj {
    uint8_t unk00[0x08];
    Sub48* subs;

    bool* hclTransformSetUsageTracker_isReadBeforeWrite(bool* out, int row, int col);
};

// src: reasoned from disassembly
bool* Obj::hclTransformSetUsageTracker_isReadBeforeWrite(bool* out, int row, int col) {
    Sub48* s = &subs[(int64_t)row * 2 + (int64_t)col];
    int32_t n = s->bitCount;
    for (int32_t i = 0; i < n; ++i) {
        if ((s->bits[i >> 5] >> (i & 0x1f)) & 1) {
            *out = true;
            return out;
        }
    }
    *out = false;
    return out;
}
}   // namespace f4m_141fb1a70

// @f4 0x141fb1ad0
// hclTransformSetUsageTracker::isWritten   hcltransformsetusagetracker.cpp:135
namespace f4m_141fb1ae0 {
struct Sub48 {
    uint8_t unk00[0x30];
    uint32_t* bits;
    uint8_t unk38[0x08];
    int32_t bitCount;
    uint8_t unk44[0x04];
};

struct Obj {
    uint8_t unk00[0x08];
    Sub48* subs;

    bool* hclTransformSetUsageTracker_isWritten(bool* out, int row, int col);
};

// src: reasoned from disassembly
bool* Obj::hclTransformSetUsageTracker_isWritten(bool* out, int row, int col) {
    Sub48* s = &subs[(int64_t)row * 2 + (int64_t)col];
    int32_t n = s->bitCount;
    for (int32_t i = 0; i < n; ++i) {
        if ((s->bits[i >> 5] >> (i & 0x1f)) & 1) {
            *out = true;
            return out;
        }
    }
    *out = false;
    return out;
}
}   // namespace f4m_141fb1ae0

// @f4 0x141fb1b40
// hclTransformSetUsageTracker::isFullyWritten   hcltransformsetusagetracker.cpp:149
namespace f4m_141fb1b50 {
struct Result_141fb1b50 {
    bool value;
    Result_141fb1b50(bool v) : value(v) {}
};

struct Cell_141fb1b50 {
    char pad[0x30];
    uint32_t* bits;
    char pad2[0x40 - 0x38];
    int count;
    char pad3[72 - 0x44];
};

struct Grid_141fb1b50 {
    char pad[8];
    Cell_141fb1b50* cells;

    Result_141fb1b50 hclTransformSetUsageTracker_isFullyWritten(int a, int b);
};

Result_141fb1b50 Grid_141fb1b50::hclTransformSetUsageTracker_isFullyWritten(int a, int b)
{
    Cell_141fb1b50* cell = &cells[(int64_t)b + (int64_t)a * 2];
    for (int i = 0; i < cell->count; ++i) {
        if (!((cell->bits[i >> 5] >> (i & 31)) & 1))
            return Result_141fb1b50(false);
    }
    return Result_141fb1b50(true);
}
}   // namespace f4m_141fb1b50

// @f4 0x141fb1ba0
// hkArrayUtil::construct<hclTransformSetUsageTracker::ComponentTransformTrackers>   hkarrayutil.inl:15
namespace f4m_141fb1bb0 {
struct Element_141fb1bb0
{
    uint64_t unk00;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t unk10;      
    uint32_t unk14;      
    uint64_t unk18;      
    uint32_t unk20;      
    uint32_t unk24;      
    uint32_t unk28;      
    uint64_t unk2c;      
    uint32_t unk34;      
    uint32_t unk38;      
    uint32_t unk3c;      
};

void hkArrayUtil_construct(Element_141fb1bb0* elements, int count)
{
    if (count <= 0)
        return;

    uint64_t n = (uint32_t)count;
    do
    {
        if (elements != 0)
        {
            int inner = 1;
            uint8_t* p = (uint8_t*)elements + 0x24;
            do
            {
                --inner;
                *(uint64_t*)(p - 0x24) = 0;
                *(uint32_t*)(p - 0x1c) = 0;
                *(uint32_t*)(p - 0x18) = 0x80000000;
                *(uint32_t*)(p - 0x14) = 0;
                *(uint64_t*)(p - 0xc) = 0;
                *(uint32_t*)(p - 4) = 0;
                *(uint32_t*)(p) = 0x80000000;
                *(uint32_t*)(p + 4) = 0;
                *(uint64_t*)(p + 0xc) = 0;
                *(uint32_t*)(p + 0x14) = 0;
                *(uint32_t*)(p + 0x18) = 0x80000000;
                *(uint32_t*)(p + 0x1c) = 0;
                p += 0x48;
            } while (inner >= 0);
        }
        elements = (Element_141fb1bb0*)((uint8_t*)elements + 0x90);
    } while (--n != 0);
}
}   // namespace f4m_141fb1bb0

// @f4 0x141fb23c0
// hclTransformSetUsage::TransformTracker::setNumberOfTransforms   hcltransformsetusage.inl:78
namespace f4m_141fb23d0 {
void hkBitFieldBase_setSizeAndFill(void* array, int value, int count, int flags);

// Sets up the object's three 0x18-byte arrays (hkBitFieldBase_setSizeAndFill) for `count` entries each.
void hclTransformSetUsage_TransformTracker_setNumberOfTransforms(char* object, int count)
{
    hkBitFieldBase_setSizeAndFill(object, 0, count, 0);
    hkBitFieldBase_setSizeAndFill(object + 0x18, 0, count, 0);
    hkBitFieldBase_setSizeAndFill(object + 0x30, 0, count, 0);
}
}   // namespace f4m_141fb23d0
