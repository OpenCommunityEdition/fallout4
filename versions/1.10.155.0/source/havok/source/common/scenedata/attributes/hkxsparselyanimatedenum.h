#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedint.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxEnum;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hkxEnum : public hkReferencedObject {
public:
    struct Item {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Item(hkFinishLoadedObjectFlag);
        Item(int, const char *);
        Item();
        static const hkInternalClassMember Members[0];
        int m_value;  // 0x0
        hkStringPtr m_name;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxEnum(hkFinishLoadedObjectFlag);
    hkxEnum();
    hkResult getNameOfValue(int, const char **) const;
    hkResult getValueOfName(const char *, int *) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkxEnum::Item, hkContainerHeapAllocator> m_items;  // 0x10
};

class hkxSparselyAnimatedEnum : public hkxSparselyAnimatedInt {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxSparselyAnimatedEnum(hkFinishLoadedObjectFlag);
    hkxSparselyAnimatedEnum();
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkxEnum> m_enum;  // 0x30
};
