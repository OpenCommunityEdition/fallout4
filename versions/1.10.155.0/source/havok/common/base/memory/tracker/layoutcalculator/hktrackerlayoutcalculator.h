#pragma once
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkStringBuf;
class hkTrackerLayoutCalculator;
class hkTrackerLayoutHandler;
class hkTrackerTypeLayout;
class hkTrackerTypeTreeCache;
class hkTrackerTypeTreeNode;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkResult;
struct hkSubString;
struct hkTrackerLayoutBlock;
struct hkTrackerLayoutTypeInfo;
template <class T, class U> class hkArray;

class hkTrackerTypeLayout : public hkReferencedObject {
public:
    struct Member {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hkTrackerTypeTreeNode * m_type;  // 0x0
        unsigned short m_offset;  // 0x8
        unsigned short m_size;  // 0xa
        const char * m_name;  // 0x10
        int m_flags;  // 0x18
    };
    typedef hkTrackerTypeTreeNode Node;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTrackerTypeLayout(const hkTrackerTypeTreeNode *, int, int);
    const hkTrackerTypeTreeNode * m_type;  // 0x10
    hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator> m_members;  // 0x18
    hkArray<char, hkContainerHeapAllocator> m_nameBuffer;  // 0x28
    unsigned char m_alignment;  // 0x38
    unsigned short m_size;  // 0x3a
    hkBool m_isVirtual;  // 0x3c
    hkBool m_fullScan;  // 0x3d
};

struct hkTrackerLayoutTypeInfo {
    unsigned __int64 m_size;  // 0x0
    int m_alignment;  // 0x8
};

struct hkTrackerLayoutBlock {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTrackerLayoutBlock(const hkTrackerTypeTreeNode *, const void *, unsigned __int64, int);
    const hkTrackerTypeTreeNode * m_type;  // 0x0
    const void * m_start;  // 0x8
    unsigned __int64 m_size;  // 0x10
    int m_arraySize;  // 0x18
    hkArray<const void *, hkContainerHeapAllocator> m_references;  // 0x20
};

class hkTrackerLayoutHandler : public hkReferencedObject {
public:
    virtual void getReferences(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &) = 0;
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    typedef hkTrackerTypeTreeNode Node;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void addHandler(const char *, hkTrackerLayoutHandler *);
    hkTrackerLayoutHandler * getHandler(const hkSubString &) const;
    hkTrackerTypeLayout * createLayout(const hkTrackerTypeTreeNode *);
    const hkTrackerTypeLayout * getLayout(const hkTrackerTypeTreeNode *);
    void setLayout(const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *);
    void getReferences(hkTrackerLayoutBlock *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &);
    void getReferencesRecursive(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &);
    hkBool isKnownType(const hkTrackerTypeTreeNode *);
    void clear();
    unsigned __int64 calcTypeSize(const hkTrackerTypeTreeNode *);
    void setTypeSize(const hkTrackerTypeTreeNode *, unsigned __int64);
    void calcMembers(const hkTrackerTypeTreeNode *, unsigned __int64, hkArray<hkTrackerTypeLayout::Member, hkContainerHeapAllocator> &, int, int);
    void calcMemberNames(const hkTrackerTypeTreeNode *, hkArray<char, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    void flattenTypes();
    hkResult calcTypeInfo(const hkTrackerTypeTreeNode *, hkTrackerLayoutTypeInfo &);
    hkTrackerTypeTreeCache * getTypeCache() const;
    hkBool isDerived(const hkSubString &, const hkSubString &) const;
    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache *);
    virtual ~hkTrackerLayoutCalculator();
    static unsigned __int64 calcBasicAlignment(hkTrackerTypeTreeNode::Type);
    static unsigned __int64 calcBasicSize(hkTrackerTypeTreeNode::Type);
protected:
    hkTrackerTypeLayout * _createClassLayout(const hkTrackerTypeTreeNode *);
    const hkTrackerTypeLayout * _getLayout(const hkTrackerTypeTreeNode *) const;
    unsigned __int64 _calcTypeSizeFromMember(const hkTrackerTypeTreeNode *);
    void _calcMemberNames(const hkTrackerTypeTreeNode *, hkStringBuf &, hkArray<char, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    hkPointerMap<const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *, hkContainerHeapAllocator> m_layoutMap;  // 0x10
    hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> m_reportedType;  // 0x20
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;  // 0x30
    hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator> m_handlers;  // 0x38
    hkPointerMap<const hkTrackerTypeTreeNode *, unsigned __int64, hkContainerHeapAllocator> m_sizeMap;  // 0x50
};
