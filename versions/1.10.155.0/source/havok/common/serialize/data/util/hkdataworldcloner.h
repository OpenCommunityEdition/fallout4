#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"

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
template <class T, class U> class hkArray;
template <class T> struct hkMapOperations;

class hkDataWorldCloner {
public:
    typedef hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> Map;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDataWorldCloner(hkDataWorld &, const hkDataWorld &);
    hkResult clone();
protected:
    void copyArray(hkDataArray &, const hkDataArray &, int);
    void copyValue(hkDataObject &, const hkDataObject &, const hkDataClass_MemberInfo &);
    hkDataClassImpl * findDestClass(const char *);
    void getClassMemberInfos(hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> &, const hkDataClass &, const hkDataClass &);
    void copyObjectMembers(hkDataObject &, const hkDataObject &);
    hkDataObject copyObject(const hkDataObject &);
    hkDataWorld & m_dstWorld;  // 0x0
    const hkDataWorld & m_srcWorld;  // 0x8
    hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> m_copied;  // 0x10
};
