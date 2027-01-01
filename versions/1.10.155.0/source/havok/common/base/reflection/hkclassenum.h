#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkCustomAttributes;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hkVariant;
template <class T, class U> class hkArray;

class hkClassEnum {
public:
    enum FlagValues {
        FLAGS_NONE,
    };
    class Item {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Item(int, const char *);
        const char * getName() const;
        int getValue() const;
        static const hkInternalClassMember Members[0];
    private:
        int m_value;  // 0x0
        const char * m_name;  // 0x8
    };
    typedef hkFlags<hkClassEnum::FlagValues, unsigned int> Flags;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkClassEnum(const char *, const hkClassEnum::Item *, int);
    const char * getName() const;
    int getNumItems() const;
    const hkClassEnum::Item & getItem(int) const;
    hkResult getNameOfValue(int, const char **) const;
    hkResult getValueOfName(const char *, int *) const;
    hkResult decomposeFlags(int, hkArray<const char *, hkContainerHeapAllocator> &, int &) const;
    unsigned int getSignature() const;
    void writeSignature(hkStreamWriter *) const;
    const hkVariant * getAttribute(const char *) const;
    hkFlags<hkClassEnum::FlagValues, unsigned int> & getFlags();
    const hkFlags<hkClassEnum::FlagValues, unsigned int> & getFlags() const;
    static const hkInternalClassMember Members[0];
private:
    const char * m_name;  // 0x0
    const hkClassEnum::Item * m_items;  // 0x8
    int m_numItems;  // 0x10
    hkCustomAttributes * m_attributes;  // 0x18
    hkFlags<hkClassEnum::FlagValues, unsigned int> m_flags;  // 0x20
};
