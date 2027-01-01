#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hkSimplePropertyValue {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSimplePropertyValue);
    static const hkClass &staticClass();
    hkSimplePropertyValue() {}
    hkSimplePropertyValue(const int p);
    hkSimplePropertyValue(const unsigned int p);
    hkSimplePropertyValue(const float p);
    hkSimplePropertyValue(void *p);
    hkSimplePropertyValue(unsigned __int64 p);
    void setReal(const float r);
    void setInt(const int i);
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
    hkSimpleProperty() {}
    hkSimpleProperty(unsigned int key, int value) : m_key(key), m_alignmentPadding(0), m_value(value) {}
    hkSimpleProperty(unsigned int key, hkSimplePropertyValue value) : m_key(key), m_alignmentPadding(0), m_value(value) {}
    hkSimpleProperty(hkFinishLoadedObjectFlag) {}
    static void mapStringToKey(const char *, unsigned int &);
    static const hkInternalClassMember Members[];
    unsigned int m_key;
    unsigned int m_alignmentPadding;
    hkSimplePropertyValue m_value;
};

#include "havok/common/base/types/properties/hksimpleproperty.inl"
