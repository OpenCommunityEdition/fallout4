#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;
struct hkSimplePropertyValue;

struct hkSimplePropertyValue {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkSimplePropertyValue();
    hkSimplePropertyValue(unsigned __int64 p);
    hkSimplePropertyValue(void * p);
    hkSimplePropertyValue(const float p);
    hkSimplePropertyValue(const unsigned int p);
    hkSimplePropertyValue(const int p);
    void setReal(const float);
    void setInt(const int);
    void setPtr(void * p);
    void setUint64(unsigned __int64 i);
    float getReal() const;
    int getInt() const;
    void * getPtr() const;
    unsigned __int64 getUint64() const;
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_data;  // 0x0
};

class hkSimpleProperty {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkSimpleProperty(hkFinishLoadedObjectFlag);
    hkSimpleProperty(unsigned int, hkSimplePropertyValue);
    hkSimpleProperty(unsigned int, int);
    hkSimpleProperty();
    static void mapStringToKey(const char *, unsigned int &);
    static const hkInternalClassMember Members[0];
    unsigned int m_key;  // 0x0
    unsigned int m_alignmentPadding;  // 0x4
    hkSimplePropertyValue m_value;  // 0x8
};
