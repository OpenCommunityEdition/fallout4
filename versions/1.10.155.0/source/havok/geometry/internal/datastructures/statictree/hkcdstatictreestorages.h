#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
namespace hkcdStaticTree { struct Codec3Axis4; struct Codec3Axis5; struct Codec3Axis6; struct CodecRaw; template <class T> struct DynamicStorage; }

namespace hkcdStaticTree {

template <class T>
struct DynamicStorage {
    typedef T Node;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    static const hkClass & staticClass();
    DynamicStorage(hkFinishLoadedObjectFlag f);
    DynamicStorage();
    ~DynamicStorage();
    void clear();
    int getNumNodes() const;
    void reserveNodes(int numNodes);
    void reserveLeaves(int);
    T * getNode(int index);
    const T * getNode(int index, bool useCache) const;
    int getMemoryFootPrint(int treeSize) const;
    void shallowCopy(const hkcdStaticTree::DynamicStorage<T> &);
    static const hkInternalClassMember Members[0];
    hkArray<T, hkContainerHeapAllocator> m_nodes;
};

class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorage4(hkFinishLoadedObjectFlag flag);
    DynamicStorage4();
    static const hkInternalClassMember Members[0];
};

class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorage5(hkFinishLoadedObjectFlag flag);
    DynamicStorage5();
    static const hkInternalClassMember Members[0];
};

class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorage6(hkFinishLoadedObjectFlag flag);
    DynamicStorage6();
    ~DynamicStorage6();
    static const hkInternalClassMember Members[0];
};

class DynamicStorage32 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::CodecRaw> {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorage32(hkFinishLoadedObjectFlag flag);
    DynamicStorage32();
    static const hkInternalClassMember Members[0];
};

}  // namespace hkcdStaticTree
