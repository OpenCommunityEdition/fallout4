#pragma once
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"

class hkBool;
class hkOstream;
class hkStackTracer;
class hkStringBuf;
class hkTrackerLayoutCalculator;
class hkTrackerTypeLayout;
class hkTrackerTypeTreeCache;
class hkTrackerTypeTreeNode;
struct hkContainerHeapAllocator;
struct hkSubString;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkArray;
template <class T, class U> class hkPointerMultiMap;

class hkScanReportUtil {
public:
    enum Traversal {
        TRAVERSAL_DEPTH_FIRST,
        TRAVERSAL_BREADTH_FIRST,
    };
    struct MemorySize {
        enum Flag {
            FLAG_PAD_RIGHT = 1,
            FLAG_PAD_LEFT,
            FLAG_RAW = 4,
        };
        MemorySize(unsigned __int64, int);
        unsigned __int64 m_size;  // 0x0
        int m_flags;  // 0x8
    };
    struct NameTypePair {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * m_name;  // 0x0
        int m_typeIndex;  // 0x8
    };
    class FollowFilter {
    public:
        typedef hkTrackerTypeTreeNode RttiNode;
        virtual ~FollowFilter();
        virtual hkBool shouldFollow(const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkTrackerLayoutCalculator *, const hkTrackerTypeLayout *, int) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    typedef hkTrackerTypeTreeNode RttiNode;
    typedef hkTrackerTypeTreeNode Node;
    typedef hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> ParentMap;
    typedef hkPointerMultiMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *> ChildMultiMap;
    typedef hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> DontFollowMap;
    typedef hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> TypeIndexMap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void findChildren(const hkTrackerScanSnapshot::Block *, const hkPointerMultiMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void appendChildren(const hkTrackerScanSnapshot::Block *, const hkPointerMultiMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void calcChildMap(const hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkPointerMultiMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *> &);
    static void calcParentMap(const hkTrackerScanSnapshot *, const hkTrackerScanSnapshot::Block *, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkScanReportUtil::Traversal);
    static void appendDepthFirstParentMap(const hkTrackerScanSnapshot *, const hkTrackerScanSnapshot::Block *, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> *, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void appendBreadthFirstParentMap(const hkTrackerScanSnapshot *, const hkTrackerScanSnapshot::Block *, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> *, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void appendParentMap(const hkTrackerScanSnapshot *, const hkTrackerScanSnapshot::Block *, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> *, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkScanReportUtil::Traversal);
    static void appendParentAndDontFollowMap(const hkTrackerScanSnapshot *, const hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> &, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void memorySizeToText(unsigned __int64, int, hkStringBuf &);
    static void writeTraceText(hkStackTracer *, hkTrackerScanSnapshot *, unsigned __int64, hkOstream &);
    static void dumpAllocationCallStack(hkStackTracer *, hkTrackerScanSnapshot *, void *, hkOstream &);
    static void dumpCallStack(hkStackTracer *, hkTrackerScanSnapshot *, int, hkOstream &);
    static void appendSpaces(hkOstream &, int);
    static void alignRight(hkOstream &, const hkSubString &, int);
    static void alignLeft(hkOstream &, const hkSubString &, int);
    static int calcMemberIndex(const hkTrackerScanSnapshot *, const hkTrackerTypeLayout *, const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *);
    static const char * calcMemberName(const hkTrackerScanSnapshot *, const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *);
    static void calcReferencedObjectRootBlocks(const hkTrackerScanSnapshot *, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void calcRootBlocks(const hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void calcTypeRootBlocks(const hkTrackerScanSnapshot *, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> &, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static const hkTrackerTypeTreeNode * getTypeTreeNode(const hkMemoryTracker::TypeDefinition *, hkTrackerTypeTreeCache *);
    static unsigned __int64 calcTotalSize(const hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void calcParentMapBlocks(const hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void findDerivedTypes(hkMemoryTracker &, const hkMemoryTracker::ClassDefinition *, hkTrackerTypeTreeCache *, hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &);
    static void findAllDerivedTypes(hkMemoryTracker &, hkTrackerTypeTreeCache *, hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &);
    static void addTypes(const hkTrackerScanSnapshot *, const hkScanReportUtil::NameTypePair *, int, hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &);
    static void appendBlocksWithTypeIndices(const hkTrackerScanSnapshot *, const hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &, const int *, int, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void appendBlocksWithTypeIndex(const hkTrackerScanSnapshot *, const hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void appendBlocksWithTypeIndex(const hkTrackerScanSnapshot *, const hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &, int, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static int getTypeIndex(const hkTrackerScanSnapshot::Block *, const hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &);
    static void setTypeIndexByNamePrefix(hkTrackerScanSnapshot *, const char *, hkBool, int, hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> &);
    static const hkTrackerTypeTreeNode * findTypeFromName(const hkTrackerScanSnapshot *, const char *);
    static void calcPath(const hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, const hkTrackerScanSnapshot::Block *, hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
    static void calcTextPath(const hkTrackerScanSnapshot *, const hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, const hkTrackerScanSnapshot::Block *, hkStringBuf &);
    static void appendBlockType(const hkTrackerScanSnapshot::Block *, hkOstream &);
    static void getBlockTypeAsText(const hkTrackerScanSnapshot::Block *, hkStringBuf &);
protected:
    static void _calcParentMap(hkTrackerScanSnapshot *, const hkArray<const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &, hkPointerMap<const hkTrackerScanSnapshot::Block *, int, hkContainerHeapAllocator> &, hkScanReportUtil::FollowFilter *, hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> &);
};
