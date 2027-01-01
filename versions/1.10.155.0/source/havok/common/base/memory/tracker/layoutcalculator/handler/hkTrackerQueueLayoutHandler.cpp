#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac5500
// hkTrackerQueueLayoutHandler::getReferences   hktrackerqueuelayouthandler.cpp:18
namespace f4m_141ac5510 {
class hkTrackerTypeTreeNode {
public:
    enum Type { TYPE_NAMED = 0x10 };
    char pad[0x20];
    const hkTrackerTypeTreeNode* m_contains;
};

class hkTrackerTypeTreeCache {
public:
    const hkTrackerTypeTreeNode* newNamedNode(hkTrackerTypeTreeNode::Type type, const char* name, hkBool isConst);
};

struct hkTrackerLayoutBlock {
    const hkTrackerTypeTreeNode* m_type;
    const void* m_start;
    hk_size_t m_size;
    int m_arraySize;
    hkArray<const void*> m_references;

    __forceinline static void* operator new(hk_size_t sz) {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)sz);
    }
    __forceinline hkTrackerLayoutBlock(const hkTrackerTypeTreeNode* type, const void* start, hk_size_t size)
        : m_type(type), m_start(start), m_size(size), m_arraySize(-1) {}
};

class hkTrackerLayoutCalculator {
public:
    char pad[0x30];
    hkTrackerTypeTreeCache* m_typeCache;

    hk_size_t calcTypeSize(const hkTrackerTypeTreeNode* type);
    void getReferencesRecursive(hkTrackerLayoutBlock* block, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

struct hkQueueRaw {
    const char* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

struct hkTrackerQueueLayoutHandler {
    void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

void hkTrackerQueueLayoutHandler::getReferences(
    hkTrackerLayoutBlock* curBlock,
    const void* curData,
    const hkTrackerTypeTreeNode* curType,
    hkTrackerLayoutCalculator* layoutCalc,
    hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    hkTrackerTypeTreeCache* typeCache = layoutCalc->m_typeCache;
    const hkTrackerTypeTreeNode* elemType = curType->m_contains;
    hk_size_t elemSize = layoutCalc->calcTypeSize(elemType);
    const hkQueueRaw* q = (const hkQueueRaw*)curData;
    int cap = q->m_capacity;
    if (cap > 0) {
        int count = q->m_elementsInUse;
        const char* data = q->m_data;
        hk_size_t totalSize = (hk_size_t)cap * elemSize;
        curBlock->m_references.pushBack(data);
        const hkTrackerTypeTreeNode* bufType = typeCache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkQueue", false);
        hkTrackerLayoutBlock* bufBlock = new hkTrackerLayoutBlock(bufType, data, totalSize);
        newBlocks.pushBack(bufBlock);
        int idx = q->m_head;
        for (int i = 0; i < count; ++i) {
            layoutCalc->getReferencesRecursive(bufBlock, data + (hk_size_t)idx * elemSize, elemType, newBlocks);
            idx = (idx + 1) % cap;
        }
    }
}
}   // namespace f4m_141ac5510

// @f4 0x141ac56b0
// hkTrackerQueueLayoutHandler::getSize   hktrackerqueuelayouthandler.cpp:53
namespace f4m_141ac56c0 {
// src: PC_PDB_2019 0x141ac56c0
// hkTrackerQueueLayoutHandler::getSize(hkTrackerTypeTreeNode const*, hkTrackerLayoutCalculator*)
unsigned __int64 hkTrackerQueueLayoutHandler_getSize(const void* node, void* calc)
{
    return 24;
}
}   // namespace f4m_141ac56c0

// @f4 0x141ac56c0
// hkQueue<unsigned char>::_getHead   hkqueue.inl:215
namespace f4m_141ac56d0 {
// src: PC_PDB_2019 0x141ac56d0  
struct hkQueue_getHead
{
    uint8_t pad0[0xc];   // 0x00
    int value;                // 0xc
    int get() const;
};

int hkQueue_getHead::get() const
{
    return value;
}
}   // namespace f4m_141ac56d0

// @f4 0x141ac56d0
// hkQueue<unsigned char>::getCapacity   hkqueue.inl:56
namespace f4m_141ac56e0 {
// src: PC_PDB_2019 0x141ac56e0  int hkQueue<unsigned char>::getCapacity() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkQueue_getCapacity() const;
};

int hkArrayBase::hkQueue_getCapacity() const
{
    return size;
}
}   // namespace f4m_141ac56e0

// @f4 0x141ac56e0
// hkQueue<unsigned char>::getData   hkqueue.inl:62
namespace f4m_141ac56f0 {
// src: PC_PDB_2019 0x141ac56f0  
struct hkQueue_getData
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkQueue_getData::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141ac56f0

// @f4 0x141ac56f0
// hkQueue<unsigned char>::getSize   hkqueue.inl:49
namespace f4m_141ac5700 {
// src: PC_PDB_2019 0x141ac5700  int hkQueue<unsigned char>::getSize() const
struct hkQueue_getSize
{
    uint8_t pad0[0x14];   // 0x00
    int value;                // 0x14
    int get() const;
};

int hkQueue_getSize::get() const
{
    return value;
}
}   // namespace f4m_141ac5700
