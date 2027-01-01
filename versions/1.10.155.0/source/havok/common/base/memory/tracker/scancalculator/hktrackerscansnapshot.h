#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"

class hkBool;
class hkTrackerLayoutCalculator;
class hkTrackerSnapshot;
class hkTrackerTypeTreeNode;
struct hkContainerHeapAllocator;

class hkTrackerScanSnapshot : public hkReferencedObject {
public:
    struct Block {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Block);
        hkBool isNamedType(const char *) const;

        Block(const hkTrackerTypeTreeNode *type, const void *start, unsigned __int64 size)
            : m_type(type), m_start(static_cast<const unsigned char *>(start)), m_size(size), m_arraySize(-1), m_startReferenceIndex(0), m_numReferences(0) {}

        const hkTrackerTypeTreeNode *m_type;
        const unsigned char *m_start;
        unsigned __int64 m_size;
        int m_arraySize;
        int m_startReferenceIndex;
        int m_numReferences;
    };
    typedef hkTrackerTypeTreeNode Node;
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerScanSnapshot);
    Block *addBlock(const hkTrackerTypeTreeNode *, const void *, unsigned __int64);
    Block *getBlock(const void *ptr) const { return m_blockMap.getWithDefault(ptr, 0); }
    Block *findBlock(const void *) const;
    void clear();
    static void orderBlocks(const Block **, int);
    void orderBlocks();
    static unsigned __int64 calcTotalUsed(const Block *const *, int);
    unsigned __int64 calcTotalUsed() const;
    void findBlocksByType(const char *, hkArray<Block *, hkContainerHeapAllocator> &) const;
    hkTrackerLayoutCalculator *getLayoutCalculator() const;
    const hkArray<Block *, hkContainerHeapAllocator> &getBlocks() const { return m_blocks; }
    const hkMemorySnapshot &getRawSnapshot() const { return m_rawSnapshot; }
    const hkArray<Block *, hkContainerHeapAllocator> &getReferences() const { return m_references; }
    hkArray<Block *, hkContainerHeapAllocator> &getReferences() { return m_references; }
    Block *const *getBlockReferences(const Block *block) const { return &m_references[block->m_startReferenceIndex]; }
    int findReferenceIndex(const Block *, const Block *) const;
    hkBool hasTraceText() const;
    const char *getTraceText(unsigned __int64) const;
    void setTraceText(unsigned __int64, const char *);
    const char *getMemorySystemStatistics() const;
    hkTrackerScanSnapshot();
    hkTrackerScanSnapshot(const hkTrackerSnapshot *, hkTrackerLayoutCalculator *);
    virtual ~hkTrackerScanSnapshot();
    static unsigned __int64 calcOrderedTotalUsed(const Block *const *, int);
protected:
    hkArray<Block *, hkContainerHeapAllocator> m_blocks;
    hkPointerMap<const void *, Block *, hkContainerHeapAllocator> m_blockMap;
    hkMemorySnapshot m_rawSnapshot;
    hkArray<Block *, hkContainerHeapAllocator> m_references;
    hkFreeList m_blockFreeList;
    hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_traceMap;
    hkArray<char, hkContainerHeapAllocator> m_traceText;
    hkArray<char, hkContainerHeapAllocator> m_typeText;
    hkArray<char, hkContainerHeapAllocator> m_memSysStatistics;
};
