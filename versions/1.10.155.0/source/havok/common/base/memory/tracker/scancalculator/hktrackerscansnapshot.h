#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkTrackerLayoutCalculator;
class hkTrackerSnapshot;
class hkTrackerTypeTreeNode;
struct hkContainerHeapAllocator;

class hkTrackerScanSnapshot : public hkReferencedObject {
public:
    struct Block {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool isNamedType(const char *) const;
        Block(const hkTrackerTypeTreeNode *, const void *, unsigned __int64);
        const hkTrackerTypeTreeNode * m_type;  // 0x0
        const unsigned char * m_start;  // 0x8
        unsigned __int64 m_size;  // 0x10
        int m_arraySize;  // 0x18
        int m_startReferenceIndex;  // 0x1c
        int m_numReferences;  // 0x20
    };
    typedef hkTrackerTypeTreeNode Node;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTrackerScanSnapshot::Block * addBlock(const hkTrackerTypeTreeNode *, const void *, unsigned __int64);
    hkTrackerScanSnapshot::Block * getBlock(const void *) const;
    hkTrackerScanSnapshot::Block * findBlock(const void *) const;
    void clear();
    static void orderBlocks(const hkTrackerScanSnapshot::Block **, int);
    void orderBlocks();
    static unsigned __int64 calcTotalUsed(const hkTrackerScanSnapshot::Block * const *, int);
    unsigned __int64 calcTotalUsed() const;
    void findBlocksByType(const char *, hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &) const;
    hkTrackerLayoutCalculator * getLayoutCalculator() const;
    const hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> & getBlocks() const;
    const hkMemorySnapshot & getRawSnapshot() const;
    const hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> & getReferences() const;
    hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> & getReferences();
    hkTrackerScanSnapshot::Block * const * getBlockReferences(const hkTrackerScanSnapshot::Block *) const;
    int findReferenceIndex(const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *) const;
    hkBool hasTraceText() const;
    const char * getTraceText(unsigned __int64) const;
    void setTraceText(unsigned __int64, const char *);
    const char * getMemorySystemStatistics() const;
    hkTrackerScanSnapshot();
    hkTrackerScanSnapshot(const hkTrackerSnapshot *, hkTrackerLayoutCalculator *);
    virtual ~hkTrackerScanSnapshot();
    static unsigned __int64 calcOrderedTotalUsed(const hkTrackerScanSnapshot::Block * const *, int);
protected:
    hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> m_blocks;  // 0x10
    hkPointerMap<const void *, hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> m_blockMap;  // 0x20
    hkMemorySnapshot m_rawSnapshot;  // 0x30
    hkArray<hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> m_references;  // 0x90
    hkFreeList m_blockFreeList;  // 0xa0
    hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;  // 0x110
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_traceMap;  // 0x118
    hkArray<char, hkContainerHeapAllocator> m_traceText;  // 0x128
    hkArray<char, hkContainerHeapAllocator> m_typeText;  // 0x138
    hkArray<char, hkContainerHeapAllocator> m_memSysStatistics;  // 0x148
};
