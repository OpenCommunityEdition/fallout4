#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkDataArray;
class hkDataClass;
class hkDataClassImpl;
class hkDataObject;
class hkDataWorld;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
struct hkResult;
template <class KEY> struct hkMapOperations;
template <class T, class Allocator> class hkArray;

class hkDataWorldCloner {
public:
    typedef hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> Map;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataWorldCloner);
    hkDataWorldCloner(hkDataWorld &, const hkDataWorld &);
    hkResult clone();
protected:
    void copyArray(hkDataArray &, const hkDataArray &, int);
    void copyValue(hkDataObject &, const hkDataObject &, const hkDataClass_MemberInfo &);
    hkDataClassImpl *findDestClass(const char *);
    void getClassMemberInfos(hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> &, const hkDataClass &, const hkDataClass &);
    void copyObjectMembers(hkDataObject &, const hkDataObject &);
    hkDataObject copyObject(const hkDataObject &);
    hkDataWorld &m_dstWorld;
    const hkDataWorld &m_srcWorld;
    hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> m_copied;
};
