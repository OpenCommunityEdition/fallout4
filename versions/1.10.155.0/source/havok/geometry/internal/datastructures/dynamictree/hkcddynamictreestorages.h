#pragma once
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreemetrics.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
namespace hkcdDynamicTree { struct AnisotropicMetric; struct Codec32; struct CodecInt16; struct CodecRawUint; struct CodecRawUlong; template <int T, class U, class V> struct DynamicStorage; }

namespace hkcdDynamicTree {

template <int T, class U, class V>
struct DynamicStorage : public hkcdDynamicTree::AnisotropicMetric {
    typedef hkcdDynamicTree::AnisotropicMetric Metric;
    typedef V Node;
    typedef typename V::Index Index;
    typedef typename V::PackAabb PackAabb;
    typedef typename V::PackAabb RawAabb;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorage(hkFinishLoadedObjectFlag f);
    DynamicStorage();
    V * getNodesBuffer();
    const V * getNodesBuffer() const;
    int getNodeCapacity() const;
    void exchange(hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, V> & other);
    void releaseAll();
    typename V::Index getFirstFreeNode() const;
    typename V::Index getNextFreeNode(typename V::Index) const;
    hkResult reserveLeaves(int numAdditionalLeaves);
    hkResult reserveNodes(int numAdditionalNodes);
    typename V::Index allocateNode();
    typename V::Index tryAllocateNode(hkResult & res);
    void releaseNode(typename V::Index node);
    static const hkInternalClassMember Members[0];
    hkArray<V, hkContainerHeapAllocator> m_nodes;
    typename V::Index m_firstFree;
};

template <class T>
struct DefaultDynamicStorage : public hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, T> {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DefaultDynamicStorage(hkFinishLoadedObjectFlag f);
    DefaultDynamicStorage();
    static const hkInternalClassMember Members[0];
};

struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStoragePtr(hkFinishLoadedObjectFlag flag);
    DynamicStoragePtr();
    static const hkInternalClassMember Members[0];
};

struct DynamicStorage32 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUint> {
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

struct DynamicStorage16 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32> {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorage16(hkFinishLoadedObjectFlag flag);
    DynamicStorage16();
    static const hkInternalClassMember Members[0];
};

struct DynamicStorageInt16 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecInt16> {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64 n, void * p);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    DynamicStorageInt16(hkFinishLoadedObjectFlag flag);
    DynamicStorageInt16();
    static const hkInternalClassMember Members[0];
};

}  // namespace hkcdDynamicTree
