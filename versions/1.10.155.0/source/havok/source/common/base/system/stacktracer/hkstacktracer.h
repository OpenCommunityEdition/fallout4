#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkMemoryAllocator;
class hkOstream;
class hkStackTracer;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
namespace hkTrait { template <int T> struct TraitBool; }

class hkStackTracer {
public:
    class CallTree {
    public:
        struct Node {
            char operator==(const hkTrait::TraitBool<1> &) const;
            Node();
            unsigned __int64 m_value;  // 0x0
            int m_parent;  // 0x8
            int m_firstChild;  // 0xc
            int m_next;  // 0x10
            int m_usageCount;  // 0x14
        };
        typedef int TraceId;
        static void * operator new(unsigned __int64, void *);
        static void operator delete(void *, unsigned __int64);
        static void operator delete(void *, void *);
        CallTree(const hkStackTracer::CallTree &);
        CallTree(hkMemoryAllocator *);
        void operator=(const hkStackTracer::CallTree &);
        ~CallTree();
        void init(hkMemoryAllocator *);
        void quit();
        int insertCallStack(const unsigned __int64 *, int);
        int insertCallStack(hkStackTracer &);
        void releaseCallStack(int);
        int getCallStack(int, unsigned __int64 *, int) const;
        int getCallStackSize(int) const;
        void getTraces(hkArray<unsigned __int64, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
        void dumpTrace(int, hkOstream &) const;
        const hkStackTracer::CallTree::Node & node(int) const;
        void swap(hkStackTracer::CallTree &);
        const hkArrayBase<hkStackTracer::CallTree::Node> & getNodes() const;
        hkBool isEmpty() const;
    protected:
        int getFreeNode();
        void removeNodeIfUnused(int);
        hkArrayBase<hkStackTracer::CallTree::Node> m_nodes;  // 0x0
        hkMemoryAllocator * m_allocator;  // 0x10
        int m_rootNode;  // 0x18
        int m_firstFreeNode;  // 0x1c
    };
    typedef void (*printFunc)(const char *, void *);
    virtual ~hkStackTracer();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStackTracer();
    void dumpStackTrace(const unsigned __int64 *, int, void (*)(const char *, void *), void *) const;
    int getStackTrace(unsigned __int64 *, int, int);
    void refreshSymbols();
    void getModuleInfo(void (*)(const char *, void *), void *) const;
    static void * getImplementation();
    static void replaceImplementation(void *);
    static void setNeedsSymInitialize(bool);
};
