#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkCustomAttributes;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hkVariant;
template <class T, class Allocator> class hkArray;

class hkClassEnum {
public:
    enum FlagValues {
        FLAGS_NONE,
    };
    class Item {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Item);
        static const hkClass &staticClass();
        Item(int, const char *);
        const char *getName() const { return m_name; }
        int getValue() const { return m_value; }
        static const hkInternalClassMember Members[];
    private:
        int m_value;
        const char *m_name;
    };
    typedef hkFlags<FlagValues, unsigned int> Flags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkClassEnum);
    static const hkClass &staticClass();
    hkClassEnum(const char *, const Item *, int);
    const char *getName() const { return m_name; }
    int getNumItems() const { return m_numItems; }
    const Item &getItem(int i) const { return m_items[i]; }
    hkResult getNameOfValue(int, const char **) const;
    hkResult getValueOfName(const char *, int *) const;
    hkResult decomposeFlags(int, hkArray<const char *, hkContainerHeapAllocator> &, int &) const;
    unsigned int getSignature() const;
    void writeSignature(hkStreamWriter *) const;
    const hkVariant *getAttribute(const char *) const;
    hkFlags<FlagValues, unsigned int> &getFlags();
    const hkFlags<FlagValues, unsigned int> &getFlags() const;
    static const hkInternalClassMember Members[];
private:
    const char *m_name;
    const Item *m_items;
    int m_numItems;
    hkCustomAttributes *m_attributes;
    hkFlags<FlagValues, unsigned int> m_flags;
};
