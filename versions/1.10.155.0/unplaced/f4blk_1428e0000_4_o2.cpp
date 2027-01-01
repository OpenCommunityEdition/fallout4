#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include <float.h>


// 1.10.163: 0x1428e4080
namespace f4m_1428e4080 {
namespace Umbra
{
    enum PrivateStatistic
    {
        PrivateStatistic0 = 0,
        PrivateStatistic1 = 1,
        PrivateStatistic2 = 2,
        PrivateStatistic3 = 3,
        PrivateStatistic4 = 4,
        PrivateStatistic5 = 5,
        PrivateStatistic6 = 6,
        PrivateStatistic7 = 7
    };
    struct RelativeOffset
    {
        uint32_t m_offset;
        bool isNull() const { return m_offset == 0; }
        RelativeOffset operator+(uint32_t bytes) const { RelativeOffset result = { m_offset + bytes }; return result; }
    };
    struct Range
    {
        uint32_t start;
        uint32_t count;
    };
    struct ImpTile
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t unk18;
        uint32_t unk1C;
        uint32_t unk20;
        uint32_t unk24;
        uint32_t unk28;
        uint8_t flags2C;
        uint8_t unk2D;
        uint8_t unk2E;
        uint8_t unk2F;
        uint32_t unk30;
        uint16_t portalCount;
        uint16_t unk36;
        uint32_t portalDataOffset;
        RelativeOffset vertexDataOffset;
        uint32_t unk40;
        uint32_t unk44;
        uint32_t unk48;
        uint32_t unk4C;
    };
    struct PortalData
    {
        Range vertices;
        Range getVertices() const { return vertices; }
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t unk18;
        uint32_t unk1C;
        uint32_t unk20;
    };
    struct PortalVertex
    {
        uint32_t flags;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
    };
    struct DataArray
    {
        const void* m_ptr;
        uint32_t m_ofs;
        size_t m_elemSize;
        int32_t m_count;
        template <typename T> T read(int64_t index) const
        {
            T result;
            memcpy(&result, static_cast<const uint8_t*>(m_ptr) + m_ofs + index * m_elemSize, sizeof(T));
            return result;
        }
    };
    class ImpTome
    {
    public:
        static unsigned int getPrivateStatistic(const ImpTome* tome, PrivateStatistic statistic);
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t unk18;
        uint32_t unk1C;
        uint32_t unk20;
        uint32_t unk24;
        uint32_t unk28;
        uint32_t unk2C;
        uint32_t unk30;
        uint32_t unk34;
        uint32_t unk38;
        uint32_t unk3C;
        uint32_t unk40;
        uint32_t unk44;
        uint32_t unk48;
        uint32_t unk4C;
        uint32_t unk50;
        uint32_t unk54;
        uint32_t unk58;
        uint32_t unk5C;
        uint32_t unk60;
        uint32_t unk64;
        uint32_t unk68;
        uint32_t unk6C;
        uint32_t unk70;
        uint32_t unk74;
        uint32_t unk78;
        uint32_t unk7C;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8C;
        int32_t tileCount;
        uint32_t unk94;
        uint32_t unk98;
        uint32_t unk9C;
        uint32_t tilesOffset;
    };
}
static_assert(sizeof(Umbra::PortalData) == 36 && sizeof(Umbra::PortalVertex) == 16, "portal and vertex stride");
static_assert(offsetof(Umbra::ImpTile, flags2C) == 0x02C, "flags2C");
static_assert(offsetof(Umbra::ImpTile, portalCount) == 0x034, "portalCount");
static_assert(offsetof(Umbra::ImpTile, portalDataOffset) == 0x038, "portalDataOffset");
static_assert(offsetof(Umbra::ImpTile, vertexDataOffset) == 0x03C, "vertexDataOffset");
static_assert(offsetof(Umbra::ImpTile, unk44) == 0x044, "unk44");
static_assert(offsetof(Umbra::ImpTile, unk4C) == 0x04C, "unk4C");
static_assert(offsetof(Umbra::ImpTome, unk74) == 0x74, "unk74");
static_assert(offsetof(Umbra::ImpTome, tileCount) == 0x90, "tileCount");
static_assert(offsetof(Umbra::ImpTome, tilesOffset) == 0xA0, "tilesOffset");
// src: PDB 1.10.155
unsigned int Umbra::ImpTome::getPrivateStatistic(const ImpTome* tome, PrivateStatistic statistic)
{
    switch (statistic)
    {
    case Umbra::PrivateStatistic0:
        return tome->unk74 * 12ULL;
    case Umbra::PrivateStatistic1:
    case Umbra::PrivateStatistic2:
    case Umbra::PrivateStatistic3:
    case Umbra::PrivateStatistic4:
    {
        unsigned int result = 0;
        for (int64_t i = 0; i < tome->tileCount; ++i)
        {
            DataArray indexTable = { tome, tome->tilesOffset, sizeof(uint32_t), tome->tileCount };
            RelativeOffset ofs = indexTable.read<RelativeOffset>(i);
            if (!ofs.isNull())
            {
                const Umbra::ImpTile* tile = reinterpret_cast<const Umbra::ImpTile*>(reinterpret_cast<const uint8_t*>(tome) + ofs.m_offset);
                if (tile != 0)
                {
                    if (statistic == Umbra::PrivateStatistic1)
                        result += tile->unk44 * 8;
                    else if (statistic == Umbra::PrivateStatistic2)
                        result += tile->unk4C << 4;
                    else if (statistic == Umbra::PrivateStatistic3)
                        result += tile->flags2C & 1;
                    else if (statistic == Umbra::PrivateStatistic4)
                        result += static_cast<uint8_t>(~tile->flags2C) & 1;
                }
            }
        }
        return result;
    }
    case Umbra::PrivateStatistic5:
    case Umbra::PrivateStatistic6:
    case Umbra::PrivateStatistic7:
    {
        unsigned int result = 0;
        for (int64_t i = 0; i < tome->tileCount; ++i)
        {
            DataArray indexTable = { tome, tome->tilesOffset, sizeof(uint32_t), tome->tileCount };
            RelativeOffset ofs = indexTable.read<RelativeOffset>(i);
            if (!ofs.isNull())
            {
                const Umbra::ImpTile* tile = reinterpret_cast<const Umbra::ImpTile*>(reinterpret_cast<const uint8_t*>(tome) + ofs.m_offset);
                if (tile != 0)
                {
                    for (int32_t portalIndex = 0; portalIndex < tile->portalCount; ++portalIndex)
                    {
                        const Umbra::PortalData* portals = reinterpret_cast<const Umbra::PortalData*>(reinterpret_cast<const uint8_t*>(tile) + tile->portalDataOffset);
                        Umbra::PortalData portal = portals[portalIndex];
                        Umbra::Range r = portal.getVertices();
                        Umbra::RelativeOffset start = tile->vertexDataOffset + r.start * sizeof(Umbra::PortalVertex);
                        uint32_t count = r.count;
                        for (int32_t vertexIndex = 0; vertexIndex < static_cast<int32_t>(count); ++vertexIndex)
                        {
                            const Umbra::PortalVertex* vertices = reinterpret_cast<const Umbra::PortalVertex*>(reinterpret_cast<const uint8_t*>(tile) + start.m_offset);
                            Umbra::PortalVertex vertex = vertices[vertexIndex];
                            if (statistic == Umbra::PrivateStatistic5)
                            {
                                bool bit27 = ((vertex.flags >> 27) & 1) != 0;
                                bool bit26 = ((vertex.flags >> 26) & 1) != 0;
                                result += !bit27 && !bit26;
                            }
                            else if (statistic == Umbra::PrivateStatistic6)
                                result += (vertex.flags >> 27) & 1;
                            else if (statistic == Umbra::PrivateStatistic7)
                                result += (vertex.flags >> 26) & 1;
                        }
                    }
                }
            }
        }
        return result;
    }
    default:
        return 0;
    }
}
}   // namespace f4m_1428e4080

// 1.10.163: 0x1428e4610
namespace f4m_1428e4610 {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t FUN_1428e4610(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace f4m_1428e4610

// 1.10.163: 0x1428e4730
namespace f4m_1428e4730 {
struct BufferSection {
    int beginOffset;
    int endOffset;
};

struct BufferBlock {
    uint8_t* begin;
    uint8_t* cursor;
    uint32_t capacity;
};

class NestedBufferWriter {
public:
    uint8_t* BeginZeroedSection80(int& relativeOffset);

private:
    void* allocator;
    BufferSection sections[16];
    int sectionDepth;
    bool hasWritableBlock;
    bool blockAllocationDisabled;
    void* blockArrayAllocator;
    BufferBlock* blocks;
    int blockCapacity;
    int blockCount;
};

// src: reasoned name, starts a nested section with an 80-byte zeroed header.
uint8_t* NestedBufferWriter::BeginZeroedSection80(int& relativeOffset) {
    const int headerSize = 80;
    const int sectionStart = sections[sectionDepth].endOffset;
    BufferBlock& block = blocks[blockCount - 1];
    uint8_t* header = block.cursor;
    memset(header, 0, headerSize);
    block.cursor += headerSize;

    relativeOffset = sections[sectionDepth].endOffset - sections[sectionDepth].beginOffset;
    sections[sectionDepth].endOffset += headerSize;
    const int sectionEnd = sections[sectionDepth].endOffset;
    ++sectionDepth;
    sections[sectionDepth].beginOffset = sectionStart;
    sections[sectionDepth].endOffset = sectionEnd;
    return header;
}
}   // namespace f4m_1428e4730

// 1.10.163: 0x1428e4800
namespace f4m_1428e4800 {
struct Mark_1428e4800
{
    int32_t start;      // +0x00
    int32_t end;        // +0x04
};

struct Block_1428e4800
{
    char* base;         // 0x00
    char* cursor;       // 0x08
    char* limit;        // 0x10
};

class Arena_1428e4800
{
public:
    char* FUN_1428e4800(int* pOffset);

    char pad00[8];
    Mark_1428e4800 marks[16];       // 0x08
    int32_t level;                  // 0x88
    char pad8c[0x98 - 0x8c];
    Block_1428e4800* blocks;        // 0x98
    char padA0[4];
    int32_t blockCount;             // 0xa4
};

char* Arena_1428e4800::FUN_1428e4800(int* pOffset)
{
    int32_t savedStart = marks[level].end;
    Block_1428e4800& block = blocks[blockCount - 1];
    char* result = block.cursor;
    memset(result, 0, 0x150);
    block.cursor += 0x150;
    *pOffset = marks[level].end - marks[level].start;
    marks[level].end += 0x150;
    int32_t end = marks[level].end;
    ++level;
    marks[level].start = savedStart;
    marks[level].end = end;
    return result;
}
}   // namespace f4m_1428e4800

// 1.10.163: 0x1428e4a70
namespace f4m_1428e4a70 {
// src: reasoned name. Array-new helper for 48-byte bounds records: writes the element count in front of the block,
// constructs each record (empty box: min = +FLT_MAX, max = -FLT_MAX; id -1; mask 0x3f; links cleared) and returns
// the first element.

struct Vector3f
{
    Vector3f(float v) : x(v), y(v), z(v) {}
    float x, y, z;
};

struct BoundsRecord
{
    BoundsRecord() : mn(3.402823466e+38f), mx(-3.402823466e+38f), id(-1), mask(0x3f), first(0), second(0) {}

    Vector3f mn;              // 00
    Vector3f mx;              // 0c
    int32_t id;               // 18
    uint32_t mask;            // 1c
    void* first;              // 20
    void* second;             // 28
};

struct ArrayHeader
{
    int32_t count;
    char pad04[0x10 - 0x04];
};

BoundsRecord* ConstructBoundsRecords(void* allocator, void* memory, int32_t count)
{
    ArrayHeader* header = (ArrayHeader*)memory;
    header->count = count;
    BoundsRecord* records = (BoundsRecord*)(header + 1);
    for (int32_t i = 0; i < count; ++i)
        ::new ((void*)&records[i]) BoundsRecord();
    return records;
}
}   // namespace f4m_1428e4a70

// 1.10.163: 0x1428e4ae0
namespace f4m_1428e4ae0 {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail_1428e4ae0
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail_1428e4ae0::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace f4m_1428e4ae0

// 1.10.163: 0x1428e4af0
namespace f4m_1428e4af0 {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail_1428e4af0
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail_1428e4af0::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace f4m_1428e4af0

// 1.10.163: 0x1428e4b00
namespace f4m_1428e4b00 {
// A bounding range whose constructor sets it empty: minimum at the largest int, maximum at the smallest.
struct IntBounds
{
	int unk00;
	int unk04;
	int minX;
	int minY;
	int maxX;
	int maxY;
	int unk18;

	IntBounds() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}
};

// A counted block: the count, then the elements from +0x10.
struct BoundsBlock
{
	int count;
	int unk04;
	void* unk08;
	IntBounds elements[1];
};

struct BoundsBuilder
{
	void* unk00;

	IntBounds* FUN_1428e4b00(BoundsBlock* a_block, int a_count);
};

// Sets the block's count, constructs each element in place and returns the first.
IntBounds* BoundsBuilder::FUN_1428e4b00(BoundsBlock* a_block, int a_count)
{
	a_block->count = a_count;
	IntBounds* elements = a_block->elements;
	for (int i = 0; i < a_count; ++i)
		new (&elements[i]) IntBounds();
	return elements;
}
}   // namespace f4m_1428e4b00

// 1.10.163: 0x1428e4b50
namespace f4m_1428e4b50 {
inline void* operator new(size_t, void* where) throw() { return where; }
struct Bound_1428e4b50
{
    Bound_1428e4b50() throw()
    {
        float* m = max;
        min[0] = FLT_MAX; min[1] = FLT_MAX; min[2] = FLT_MAX;
        m[0] = -FLT_MAX; m[1] = -FLT_MAX; m[2] = -FLT_MAX;
    }
    uint32_t id;
    float min[3];
    float max[3];
};

struct Block_1428e4b50
{
    int count;                  // 0x00
    char pad04[0xc];
    Bound_1428e4b50 bounds[1];  // 0x10
};

Bound_1428e4b50* FUN_1428e4b50(void* unused, Block_1428e4b50* block, int count)
{
    block->count = count;
    Bound_1428e4b50* bounds = block->bounds;
    for (int i = 0; i < count; ++i)
        new (&bounds[i]) Bound_1428e4b50();
    return bounds;
}
}   // namespace f4m_1428e4b50

// 1.10.163: 0x1428e4bb0
namespace f4m_1428e4bb0 {
namespace Umbra
{
class RuntimeTomeGenerator
{
 public:
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

class Base
{
 protected:
    template <class T> T* newArray(void* memory, int count);
};

template <class T> T* Base::newArray(void* memory, int count)
{
    *(int*)memory = count;
    T* data = (T*)((char*)memory + 16);
    for (int i = 0; i < count; i++)
        new (&data[i]) T();
    return data;
}

// src: PDB 1.10.155 0x1428e4bb0 (Umbra::Base::newArray<Umbra::RuntimeTomeGenerator::GeneratorTile>)
template RuntimeTomeGenerator::GeneratorTile* Base::newArray<RuntimeTomeGenerator::GeneratorTile>(void* memory, int count);
}
}   // namespace f4m_1428e4bb0

// 1.10.163: 0x1428e4c00
namespace f4m_1428e4c00 {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail_1428e4c00
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail_1428e4c00::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace f4m_1428e4c00

// 1.10.163: 0x1428e4c10
namespace f4m_1428e4c10 {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail_1428e4c10
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail_1428e4c10::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace f4m_1428e4c10

// 1.10.163: 0x1428e4c20
namespace f4m_1428e4c20 {
// Stores the given value into the object and returns the field at +0x10.
// src: reasoned name

class StoreReturnTail_1428e4c20
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void* Apply(void* target, int value);
};

void* StoreReturnTail_1428e4c20::Apply(void* target, int value)
{
    char* base = static_cast<char*>(target);
    *reinterpret_cast<int*>(base) = value;
    return base + 16;
}
}   // namespace f4m_1428e4c20

// 1.10.163: 0x1428e4c30
namespace f4m_1428e4c30 {
struct Object
{
    int32_t value;
    uint8_t unknown004[0xC];
    uint32_t elements[1];
};

uint32_t* FUN_1428e4c30(void* context, Object* object, int32_t count)
{
    object->value = count;
    uint32_t* elements = object->elements;
    int64_t remaining = count;
    if (count > 0)
    {
        uint32_t* current = elements;
        do
        {
            if (current)
                *current = 0;
            ++current;
        } while (--remaining != 0);
    }
    return elements;
}
}   // namespace f4m_1428e4c30

// 1.10.163: 0x1428e4c60
namespace f4m_1428e4c60 {
namespace Umbra
{
class Portal
{
 public:
    Portal() : a(0), b(0), c(0), d(0) {}

    int a;
    int b;
    int c;
    int d;
};

class Base
{
 protected:
    Portal* FUN_1428e4c60(void* memory, int count);
};

// src: no PDB name for this address; same shape as Umbra::Base::newArray<T> (0x1428e4bb0) for a 16-byte zeroed cell
Portal* Base::FUN_1428e4c60(void* memory, int count)
{
    *(int*)memory = count;
    Portal* data = (Portal*)((char*)memory + 16);
    for (int i = 0; i < count; i++)
        new (&data[i]) Portal();
    return data;
}
}
}   // namespace f4m_1428e4c60

// 1.10.163: 0x1428e4ca0
namespace f4m_1428e4ca0 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeDwordFieldsAt0And0(uint32_t* a, uint32_t* b) {
    const uint32_t first = b[0];
    const uint32_t second = a[0];
    a[0] = first;
    b[0] = second;
}
}   // namespace f4m_1428e4ca0
