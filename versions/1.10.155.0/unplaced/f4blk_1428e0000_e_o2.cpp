#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
namespace Umbra { class OutOfMemoryException {}; }

// 1.10.163: 0x1428ee000
namespace f4m_1428ee000 {
namespace Umbra
{
class Allocator;

template<class T>
class Array
{
public:
    bool resize(int count);

    Allocator* allocator;
    T* data;
    int capacity;
    int size;
};

// Field names are guesses from how this function walks the links.
struct CellLink
{
    uint64_t uiUnknown00; // meaning unknown
    int target;           // cell reached through this link
    int iUnknown0C;       // meaning unknown
    int next;             // next link of the same cell, -1 ends the chain
    int iUnknown14;       // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
};

struct ExternalLink
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    int target;           // cell reached through this link
    int iUnknown1C;       // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
};

struct CellGraph
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    Array<CellLink> links;          // 68
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    Array<int> firstLink;           // C8
    Array<ExternalLink> extLinks;   // E0
    uint64_t uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    Array<int> cellBit;             // 160
};

struct TileHeader
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    uint32_t uiFlags : 5;     // meaning unknown
    uint32_t uiCellCount : 27;
};

struct TileSource
{
    uint64_t uiUnknown00; // meaning unknown
    TileHeader* header;
};
}

namespace Umbra
{
inline void setBit(unsigned int* words, int bit)
{
    words[bit >> 5] |= 1 << (bit & 31);
}
}

bool FUN_1428f2fd0(Umbra::Array<unsigned int>* pArray, int count); // Array<unsigned int>::reset (guess)

// Real name unknown. Sets the bit of each listed cell and, optionally, of the cells its links reach.
void FUN_1428ee000(Umbra::CellGraph* graph, void* unused, Umbra::Array<int>* cells, bool followLinks,
                   Umbra::Array<unsigned int>* bits, Umbra::TileSource* source)
{
    FUN_1428f2fd0(bits, 0);
    if (cells->size == 0 || graph->cellBit.size == 0)
        return;

    int cellCount = source->header->uiCellCount;
    bits->resize((cellCount + 31) >> 5);
    memset(bits->data, 0, bits->size * 4);

    for (int i = 0; i < cells->size; i++)
    {
        int cell = cells->data[i];
        int link = graph->firstLink.data[cells->data[i]];
        if (cell == -1)
            continue;
        Umbra::setBit(bits->data, graph->cellBit.data[cell]);
        if (!followLinks || link >= graph->links.size)
            continue;
        for (link = graph->links.data[link].next; link != -1; link = graph->links.data[link].next)
        {
            int target;
            if (link >= graph->links.size)
                target = graph->extLinks.data[link - graph->links.size].target;
            else
                target = graph->links.data[link].target;
            Umbra::setBit(bits->data, graph->cellBit.data[target]);
        }
    }
}
}   // namespace f4m_1428ee000

// 1.10.163: 0x1428ee1a0
namespace f4m_1428ee1a0 {
// Recursive assignment of shape ids to the nodes of a split tree: each interior node
// partitions the id range by its split plane, leaves link their single id to the node.

struct BoxBounds
{
    float min[3];
    float max[3];

    BoxBounds() {}

    BoxBounds(const BoxBounds& other)
    {
        min[0] = other.min[0];
        min[1] = other.min[1];
        min[2] = other.min[2];
        max[0] = other.max[0];
        max[1] = other.max[1];
        max[2] = other.max[2];
    }
};

struct TreeNode
{
    BoxBounds bounds;      // 0x00
    uint8_t unknown18[0x14];
    uint32_t flags;        // 0x2c
};

struct NodeSource
{
    uint8_t unknown00[0xa0];
    uint32_t nodeTableOffset; // 0xa0: byte offset from this object to its node pointer table

    TreeNode* GetNode(int32_t index)
    {
        return reinterpret_cast<TreeNode**>(reinterpret_cast<char*>(this) + nodeTableOffset)[index];
    }
};

struct SplitTree
{
    uint8_t unknown00[8];
    uint32_t* axisBits;    // 0x08: two bits per node, 3 marks a leaf
    uint8_t unknown10[8];
    char* splitData;       // 0x18
    uint32_t splitOffset;  // 0x20
    uint8_t unknown24[4];
    int32_t splitCount;    // 0x28

    int32_t GetAxis(int32_t index)
    {
        return (axisBits[(index * 2) >> 5] >> ((index & 15) * 2)) & 3;
    }

    float GetSplit(int32_t index)
    {
        return reinterpret_cast<float*>(splitData + splitOffset)[index];
    }

    // Returns the child base index of a node.
    int32_t FUN_1428e3630(int32_t index);
};

struct ShapeEntry
{
    TreeNode* node;        // 0x00
    int32_t slot;          // 0x08
    uint8_t unknown0c[0x24];
};

struct ShapeTreeBuilder
{
    uint8_t unknown00[0x70];
    ShapeEntry* entries;   // 0x70
    uint8_t unknown78[4];
    int32_t entryCount;    // 0x7c
    uint8_t unknown80[0xd0];
    int32_t* slotForNode;  // 0x150
    uint8_t unknown158[0x10];
    int32_t* nodeForSlot;  // 0x168

    BoxBounds* FUN_1428ec220(BoxBounds* bounds, int32_t id);
    int32_t FUN_1428eead0(int32_t id);

    void Link(int32_t nodeIndex, int32_t slot)
    {
        nodeForSlot[slot] = nodeIndex;
        slotForNode[nodeIndex] = slot;
    }

    void FUN_1428ee1a0(NodeSource* source, SplitTree* tree, int32_t nodeIndex, int32_t* ids, int32_t count,
                       const BoxBounds* bounds);
};

void ShapeTreeBuilder::FUN_1428ee1a0(NodeSource* source, SplitTree* tree, int32_t nodeIndex, int32_t* ids,
                                     int32_t count, const BoxBounds* bounds)
{
    int32_t axis = tree->GetAxis(nodeIndex);
    TreeNode* node = source->GetNode(nodeIndex);
    BoxBounds shapeBounds;

    if (axis == 3)
    {
        if (count == 1)
        {
            if (ids[0] >= entryCount)
            {
                if (!(node->flags & 2))
                    return;

                BoxBounds nodeBounds = node->bounds;
                const BoxBounds* found = FUN_1428ec220(&shapeBounds, ids[0]);
                if (found->min[0] == nodeBounds.min[0] && found->min[1] == nodeBounds.min[1] &&
                    found->min[2] == nodeBounds.min[2] && found->max[0] == nodeBounds.max[0] &&
                    found->max[1] == nodeBounds.max[1] && found->max[2] == nodeBounds.max[2])
                {
                    Link(nodeIndex, FUN_1428eead0(ids[0]));
                }
            }
            else if (node == entries[ids[0]].node)
            {
                Link(nodeIndex, entries[ids[0]].slot);
            }
        }
        return;
    }

    float split;
    if (nodeIndex < tree->splitCount)
        split = tree->GetSplit(nodeIndex);
    else
        split = (bounds->max[axis] + bounds->min[axis]) * 0.5f;

    BoxBounds lowBounds(*bounds);
    BoxBounds highBounds(*bounds);
    lowBounds.max[axis] = split;
    highBounds.min[axis] = split;

    int32_t i = 0;
    int32_t lowCount = 0;
    for (; i < count; ++i)
    {
        FUN_1428ec220(&shapeBounds, ids[i]);
        if (split >= shapeBounds.max[axis])
        {
            if (i != lowCount)
            {
                int32_t swapped = ids[i];
                ids[i] = ids[lowCount];
                ids[lowCount] = swapped;
            }
            ++lowCount;
        }
        else if (shapeBounds.min[axis] >= split)
        {
            continue;
        }
        else
        {
            if (ids[i] < entryCount && node == entries[ids[i]].node)
                Link(nodeIndex, entries[ids[i]].slot);

            int32_t removed = ids[i];
            ids[i] = ids[count - 1];
            ids[count - 1] = removed;
            --count;
            --i;
        }
    }

    FUN_1428ee1a0(source, tree, tree->FUN_1428e3630(nodeIndex) * 2 - 1, ids, lowCount, &lowBounds);
    FUN_1428ee1a0(source, tree, tree->FUN_1428e3630(nodeIndex) * 2, &ids[lowCount], count - lowCount, &highBounds);
}
}   // namespace f4m_1428ee1a0

// 1.10.163: 0x1428eead0
namespace f4m_1428eead0 {
struct Entry_1428eead0 {
    char pad00[0x18];
    uint32_t value;  // 18
    char pad1c[0x14];
};
struct First_1428eead0 {
    char pad00[8];
    uint32_t value;  // 08
    char pad0c[0x24];
};
struct Object_1428eead0 {
    char pad00[0x70];
    First_1428eead0* first;   // 70
    char pad78[4];
    int32_t split;            // 7C
    char pad80[0x68];
    Entry_1428eead0* second;  // E8
};

// The value of entry index: from the first table below the split, else from the second.
uint32_t FUN_1428eead0(Object_1428eead0* object, int index)
{
    int split = object->split;
    if (index >= split) {
        return object->second[index - split].value;
    }
    return object->first[index].value;
}
}   // namespace f4m_1428eead0
