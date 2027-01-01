#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringBuf;
class hkUuid;
struct hkInternalClassMember;
struct hkResult;
namespace hkTrait { template <int T> struct TraitBool; }

class hkUuid {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    bool operator==(const hkUuid &) const;
    char operator==(const hkTrait::TraitBool<1> &) const;
    static const hkClass & staticClass();
    hkUuid(hkFinishLoadedObjectFlag);
    hkUuid(unsigned int, unsigned int, unsigned int, unsigned int);
    static const hkUuid & getNil();
    static bool isValidUuidString(const char *);
    void setRandom();
    hkResult setFromString(const char *);
    void setCombination(const hkUuid &, const char *);
    void setCombination(const hkUuid &, const hkUuid &);
    bool operator!=(const hkUuid &) const;
    const char * toString(hkStringBuf &) const;
    unsigned int getData(int) const;
    void setData(int, unsigned int);
    static const hkInternalClassMember Members[0];
protected:
    unsigned int m_data[4];  // 0x0
};
