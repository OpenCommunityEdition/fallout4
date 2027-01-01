#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hkpShapeKeyTable {
public:
    struct Block {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Block);
        static const hkClass &staticClass();
        Block();
        ~Block();
        static const hkInternalClassMember Members[];
        unsigned int m_slots[63];
        Block *m_next;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeKeyTable);
    static const hkClass &staticClass();
    hkpShapeKeyTable(hkFinishLoadedObjectFlag);
    hkpShapeKeyTable();
    ~hkpShapeKeyTable();
    void insert(unsigned int);
    void remove(unsigned int);
    bool exists(unsigned int) const;
    bool isEmpty() const { return m_occupancyBitField == 0; }
    void clear();
    void getDistribution(hkArray<int, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
protected:
    Block *m_lists;
    unsigned int m_occupancyBitField;
};
