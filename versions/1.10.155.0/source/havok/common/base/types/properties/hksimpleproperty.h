#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkSimplePropertyValue;

struct hkSimplePropertyValue {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimplePropertyValue);
    static const hkClass &staticClass();
    hkSimplePropertyValue();
    hkSimplePropertyValue(unsigned __int64 p);
    hkSimplePropertyValue(void *p);
    hkSimplePropertyValue(const float p);
    hkSimplePropertyValue(const unsigned int p);
    hkSimplePropertyValue(const int p);
    void setReal(const float);
    void setInt(const int);
    void setPtr(void *p);
    void setUint64(unsigned __int64 i);
    float getReal() const;
    int getInt() const;
    void *getPtr() const;
    unsigned __int64 getUint64() const;
    static const hkInternalClassMember Members[];
    unsigned __int64 m_data;
};

class hkSimpleProperty {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimpleProperty);
    static const hkClass &staticClass();
    hkSimpleProperty(hkFinishLoadedObjectFlag);
    hkSimpleProperty(unsigned int, hkSimplePropertyValue);
    hkSimpleProperty(unsigned int, int);
    hkSimpleProperty();
    static void mapStringToKey(const char *, unsigned int &);
    static const hkInternalClassMember Members[];
    unsigned int m_key;
    unsigned int m_alignmentPadding;
    hkSimplePropertyValue m_value;
};
