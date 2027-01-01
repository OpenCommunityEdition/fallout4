#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/scenedata/attributes/hkxsparselyanimatedint.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxEnum;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hkxEnum : public hkReferencedObject {
public:
    struct Item {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Item);
        static const hkClass &staticClass();
        Item(hkFinishLoadedObjectFlag f) : m_name(f) {}
        Item(int, const char *);
        Item();
        static const hkInternalClassMember Members[];
        int m_value;
        hkStringPtr m_name;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxEnum);
    static const hkClass &staticClass();
    hkxEnum(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_items(f) {}
    hkxEnum();
    hkResult getNameOfValue(int, const char **) const;
    hkResult getValueOfName(const char *, int *) const;
    static const hkInternalClassMember Members[];
    hkArray<Item, hkContainerHeapAllocator> m_items;
};

class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxSparselyAnimatedEnum);
    static const hkClass &staticClass();
    hkxSparselyAnimatedEnum(hkFinishLoadedObjectFlag f) : hkxSparselyAnimatedInt(f), m_enum(f) {}
    hkxSparselyAnimatedEnum();
    static const hkInternalClassMember Members[];
    hkRefPtr<hkxEnum> m_enum;
};
