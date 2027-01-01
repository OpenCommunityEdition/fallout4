#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>


// 1.10.163: 0x1428e39b0
namespace f4m_1428e39b0 {
// src: reasoned - allocates the requested number of bytes through malloc.
void* AllocateBytes(const void*, size_t size)
{
    return malloc(size);
}
}   // namespace f4m_1428e39b0

// 1.10.163: 0x1428e39c0
namespace f4m_1428e39c0 {
// src: reasoned - releases the supplied allocation through free.
void FreeAllocation(const void*, void* allocation)
{
    free(allocation);
}
}   // namespace f4m_1428e39c0

// 1.10.163: 0x1428e39d0
namespace f4m_1428e39d0 {
// src: REASONED -- lazy one-time setup of Umbra's system-allocator TLS slot.
extern const void* DAT_1467336e0;
extern uint32_t DAT_1467336e8;
extern uint32_t DAT_1467336f0;
extern const void* const DAT_1430a08e8[];   // ??_7SystemAllocator@Umbra@@6B@
uint32_t FUN_14291c620();

struct AllocatorState
{
    AllocatorState() {}
    ~AllocatorState();
};
struct AllocatorInit : AllocatorState
{
    int reserved;
    AllocatorInit()
    {
        DAT_1467336e0 = DAT_1430a08e8;
        DAT_1467336e8 = FUN_14291c620();
    }
};

const void* FUN_1428e39d0()
{
    const void* state = &DAT_1467336e0;
    if (DAT_1467336f0 == 0)
    {
        new ((void*)state) AllocatorInit;
        DAT_1467336f0 = 1;
    }
    return state;
}
}   // namespace f4m_1428e39d0

// 1.10.163: 0x1428e3bd0
namespace f4m_1428e3bd0 {
// The part at 0x08: a block whose first word is its size including an 8-byte header.
struct FUN_1428e3bd0_Block
{
    void FUN_14291ce50(uint64_t payloadSize);
    uint32_t size; // 0x00
};

// Reasoned: hands the block its payload size.
struct FUN_1428e3bd0_Owner
{
    void FUN_1428e3bd0();

    uint64_t            unk00;
    FUN_1428e3bd0_Block block; // 0x08
};

void FUN_1428e3bd0_Owner::FUN_1428e3bd0()
{
    block.FUN_14291ce50((uint64_t)block.size - 8);
}
}   // namespace f4m_1428e3bd0

// 1.10.163: 0x1428e3be0
namespace f4m_1428e3be0 {
extern float DAT_142c48d60;
extern float DAT_142c92198;

float FUN_1428e3be0(int value, float scale, float factor)
{
    float result = DAT_142c48d60;
    float converted = (float)value * DAT_142c92198;
    result = (result - converted) * scale + converted * factor;
    return result;
}
}   // namespace f4m_1428e3be0

// 1.10.163: 0x1428e3c10
namespace f4m_1428e3c10 {
struct Object_1428e3c10 {
    char pad00[0x44];
    uint32_t count;   // 44
    char pad48[4];
    uint32_t pairs;   // 4C
};

// Size in bytes of count + 2*pairs 8-byte entries.
size_t FUN_1428e3c10(Object_1428e3c10* object)
{
    return (object->count + object->pairs * static_cast<size_t>(2)) * 8;
}
}   // namespace f4m_1428e3c10

// 1.10.163: 0x1428e3c20
namespace f4m_1428e3c20 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_1428e3c20(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u40;
	apArg1->p0 = apThis;
	apArg1->uc = 8;
	apArg1->u8 = v0;
	apArg1->u10 = 0xffffffff;
	return apArg1;
}
}   // namespace f4m_1428e3c20

// 1.10.163: 0x1428e3c40
namespace f4m_1428e3c40 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    unsigned short unk04;
};

unsigned short FUN_1428e3c40(C* self)
{
    return self->unk04;
}
}   // namespace f4m_1428e3c40

// 1.10.163: 0x1428e3c50
namespace f4m_1428e3c50 {
void* FUN_1428e3c50(void* self) {
    return self;
}
}   // namespace f4m_1428e3c50

// 1.10.163: 0x1428e3c60
namespace f4m_1428e3c60 {
namespace Umbra
{
class Vector3
{
public:
    float x;
    float y;
    float z;
};

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;
};

// Packed 64-bit view-tree node stored in the tile payload:
// bits  0..29: splitting plane index
// bit      30: near child is a cell (otherwise a child node)
// bit      31: far child is a cell (otherwise a child node)
// bits 32..47: near child index (0xffff = invalid / no cell)
// bits 48..63: far child index (0xffff = invalid / no cell)
struct ViewTreeNode
{
    uint64_t data;

    int getPlaneIndex() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) & 0x3fffffffu);
    }

    // Q14: returning the low flags word while shifting the high child pair in place
    // keeps the node word in rax, flags in ecx, and the sign-extended node index in rcx.
    uint32_t popFlags()
    {
        uint32_t flags = static_cast<uint32_t>(data);
        data >>= 32;
        return flags;
    }

    int getNearChild() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) & 0xffffu);
    }

    int getFarChild() const
    {
        return static_cast<int>(static_cast<uint32_t>(data) >> 16);
    }
};

static inline bool isNearCell(uint32_t flags)
{
    return (flags & (1u << 30)) != 0;
}

static inline bool isFarCell(uint32_t flags)
{
    return (flags & (1u << 31)) != 0;
}

// Q14: explicit accumulation order evaluates the x term first into xmm2.
static inline float dot3(const Vector3& a, const Vector4& b)
{
    float d = a.x * b.x;
    d += a.y * b.y;
    d += a.z * b.z;
    return d;
}

class ImpTile
{
public:
    uint8_t unk00[0x40];
    uint32_t m_viewTreeNodesOffset;  // +0x40: byte offset from tile base to ViewTreeNode array
    uint32_t m_viewTreeNodeCount;    // +0x44
    uint32_t m_viewTreePlanesOffset; // +0x48: byte offset from tile base to Vector4 plane array
    uint32_t m_viewTreePlaneCount;   // +0x4c

    uint32_t FUN_1428e3e70(int lutIndex) const;
    int findCell(int lutIndex, const Vector3& pos) const; // src: reasoned
};

// Look up the cell for a cell-map LUT entry; when the entry's high bit is set,
// traverse the tile's view tree from that root node using the query position.
int ImpTile::findCell(int lutIndex, const Vector3& pos) const
{
    uint32_t cell = FUN_1428e3e70(lutIndex);
    if (static_cast<int>(cell) >= 0)
        return static_cast<int>(cell);
    if (cell == 0xffffffffu)
        return -1;

    int node = static_cast<int>(cell & 0x7fffffffu);
    const uint8_t* bytes = reinterpret_cast<const uint8_t*>(this);
    const Vector4* planes = reinterpret_cast<const Vector4*>(bytes + m_viewTreePlanesOffset);

    for (;;)
    {
        // Q14: right-associated byte offset keeps the nodes offset in r9 and adds this on load.
        ViewTreeNode nd = *reinterpret_cast<const ViewTreeNode*>(
            bytes + (m_viewTreeNodesOffset + static_cast<int64_t>(node) * 8));
        int planeIdx = nd.getPlaneIndex();
        float dist = dot3(pos, planes[planeIdx]) + planes[planeIdx].w;
        uint32_t flags = nd.popFlags();

        if (dist < 0.0f)
        {
            if (isNearCell(flags))
                return nd.getNearChild() == 0xffff ? -1 : nd.getNearChild();
            node = nd.getNearChild();
        }
        else
        {
            if (isFarCell(flags))
                return nd.getFarChild() == 0xffff ? -1 : nd.getFarChild();
            node = nd.getFarChild();
        }
    }
}
}
}   // namespace f4m_1428e3c60

// 1.10.163: 0x1428e3e70
namespace f4m_1428e3e70 {
namespace Umbra
{

struct RelativeOffset
{
    uint32_t m_offset;

    inline bool isNull() const { return m_offset == 0; }
};

class ImpTile
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint32_t m_flags;
    uint32_t m_treeDataOffset;
    RelativeOffset m_cellMapOffset;

    uint32_t getNodeData(int index) const; // src: reasoned (Umbra::ImpTile cell-map entry lookup; sibling of ImpTile::getCellMap 0x1428e3d50, called by 0x1428e3c60 and 0x142903700)
};

// Shared Umbra bit-stream helper (kept out-of-line at 0x1428e4610, 116 bytes).
static inline uint32_t readBits(const uint32_t* words, int bitOffset, unsigned int width)
{
    unsigned int wordIndex = static_cast<unsigned int>(bitOffset >> 5);
    int shift = bitOffset & 31;
    uint32_t lo = words[wordIndex] >> shift;
    uint32_t hi = (words[wordIndex + 1] << (32 - shift)) & ~((1u << (31 - shift)) - 1);
    return (lo | hi) & ((1u << width) - 1);
}

uint32_t ImpTile::getNodeData(int index) const
{
    RelativeOffset cellMapOffset = m_cellMapOffset;
    if (cellMapOffset.isNull())
        return 0xffffffffu;

    unsigned int width = m_flags & 31;
    const uint32_t* words = reinterpret_cast<const uint32_t*>(
        reinterpret_cast<const uint8_t*>(this) + cellMapOffset.m_offset);
    int bitPosition = static_cast<int>(width) * index;
    uint64_t window = *reinterpret_cast<const uint64_t*>(words + (static_cast<int64_t>(bitPosition) >> 5));
    uint32_t value = readBits(reinterpret_cast<const uint32_t*>(&window), bitPosition & 31, width);

    uint32_t fieldMask = (1u << width) - 1;
    if (value & (1u << (width - 1)))
    {
        if (value == fieldMask)
            value = 0xffffffffu;
        else
            value = (value & (fieldMask >> 1)) | 0x80000000u;
    }
    return value;
}

}
}   // namespace f4m_1428e3e70
