#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringBuf;
class hkUuid;
struct hkInternalClassMember;
struct hkResult;

class hkUuid {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkUuid);
    bool operator==(const hkUuid &) const;
    HK_DECLARE_POD_TYPE();
    static const hkClass &staticClass();
    hkUuid(hkFinishLoadedObjectFlag);
    hkUuid(unsigned int, unsigned int, unsigned int, unsigned int);
    static const hkUuid &getNil();
    static bool isValidUuidString(const char *);
    void setRandom();
    hkResult setFromString(const char *);
    void setCombination(const hkUuid &, const char *);
    void setCombination(const hkUuid &, const hkUuid &);
    bool operator!=(const hkUuid &) const;
    const char *toString(hkStringBuf &) const;
    unsigned int getData(int) const;
    void setData(int, unsigned int);
    static const hkInternalClassMember Members[];
protected:
    unsigned int m_data[4];
};
