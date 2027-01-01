#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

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
template <class T, class Allocator> class hkArray;

class hkTrackerTypeLayout : public hkReferencedObject {
public:
    struct Member {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Member);
        const hkTrackerTypeTreeNode *m_type;
        unsigned short m_offset;
        unsigned short m_size;
        const char *m_name;
        int m_flags;
    };
    typedef hkTrackerTypeTreeNode Node;
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerTypeLayout);
    hkTrackerTypeLayout(const hkTrackerTypeTreeNode *, int, int);
    const hkTrackerTypeTreeNode *m_type;
    hkArray<Member, hkContainerHeapAllocator> m_members;
    hkArray<char, hkContainerHeapAllocator> m_nameBuffer;
    unsigned char m_alignment;
    unsigned short m_size;
    hkBool m_isVirtual;
    hkBool m_fullScan;
};

struct hkTrackerLayoutTypeInfo {
    unsigned __int64 m_size;
    int m_alignment;
};

struct hkTrackerLayoutBlock {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTrackerLayoutBlock);
    hkTrackerLayoutBlock(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode, const void *apBuffer, unsigned __int64 aiValue, int aiValue2) :
        m_type(apTrackerTypeTreeNode),
        m_start(apBuffer),
        m_size(aiValue),
        m_arraySize(aiValue2) {
    }
    const hkTrackerTypeTreeNode *m_type;
    const void *m_start;
    unsigned __int64 m_size;
    int m_arraySize;
    hkArray<const void *, hkContainerHeapAllocator> m_references;
};

class hkTrackerLayoutHandler : public hkReferencedObject {
public:
    virtual void getReferences(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &) = 0;
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerLayoutHandler);
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    typedef hkTrackerTypeTreeNode Node;
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerLayoutCalculator);
    void addHandler(const char *, hkTrackerLayoutHandler *);
    hkTrackerLayoutHandler *getHandler(const hkSubString &) const;
    hkTrackerTypeLayout *createLayout(const hkTrackerTypeTreeNode *);
    const hkTrackerTypeLayout *getLayout(const hkTrackerTypeTreeNode *);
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
    hkTrackerTypeTreeCache *getTypeCache() const { return m_typeCache; }
    hkBool isDerived(const hkSubString &, const hkSubString &) const;
    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache *);
    virtual ~hkTrackerLayoutCalculator();
    static unsigned __int64 calcBasicAlignment(hkTrackerTypeTreeNode::Type);
    static unsigned __int64 calcBasicSize(hkTrackerTypeTreeNode::Type);
protected:
    hkTrackerTypeLayout *_createClassLayout(const hkTrackerTypeTreeNode *);
    const hkTrackerTypeLayout *_getLayout(const hkTrackerTypeTreeNode *type) const { return m_layoutMap.getWithDefault(type, 0); }
    unsigned __int64 _calcTypeSizeFromMember(const hkTrackerTypeTreeNode *);
    void _calcMemberNames(const hkTrackerTypeTreeNode *, hkStringBuf &, hkArray<char, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    hkPointerMap<const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *, hkContainerHeapAllocator> m_layoutMap;
    hkPointerMap<const hkTrackerTypeTreeNode *, int, hkContainerHeapAllocator> m_reportedType;
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
    hkStorageStringMap<hkTrackerLayoutHandler *, hkContainerHeapAllocator> m_handlers;
    hkPointerMap<const hkTrackerTypeTreeNode *, unsigned __int64, hkContainerHeapAllocator> m_sizeMap;
};
