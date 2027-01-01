#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkMemoryAllocator;
class hkOstream;
class hkStackTracer;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkStackTracer {
public:
    class CallTree {
    public:
        struct Node {
            HK_DECLARE_POD_TYPE();
            Node();
            unsigned __int64 m_value;
            int m_parent;
            int m_firstChild;
            int m_next;
            int m_usageCount;
        };
        typedef int TraceId;
        HK_DECLARE_PLACEMENT_ALLOCATOR();
        CallTree(const CallTree &);
        CallTree(hkMemoryAllocator *a) : m_allocator(a), m_rootNode(-1), m_firstFreeNode(-1) {}
        void operator=(const CallTree &);
        ~CallTree();
        void init(hkMemoryAllocator *a) { m_allocator = a; }
        void quit();
        int insertCallStack(const unsigned __int64 *, int);
        int insertCallStack(hkStackTracer &);
        void releaseCallStack(int);
        int getCallStack(int, unsigned __int64 *, int) const;
        int getCallStackSize(int) const;
        void getTraces(hkArray<unsigned __int64, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &) const;
        void dumpTrace(int, hkOstream &) const;
        const CallTree::Node &node(int) const;
        void swap(CallTree &);
        const hkArrayBase<CallTree::Node> &getNodes() const;
        hkBool isEmpty() const;
    protected:
        int getFreeNode();
        void removeNodeIfUnused(int);
        hkArrayBase<CallTree::Node> m_nodes;
        hkMemoryAllocator *m_allocator;
        int m_rootNode;
        int m_firstFreeNode;
    };
    typedef void (*printFunc)(const char *, void *);
    virtual ~hkStackTracer();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStackTracer);
    hkStackTracer();
    void dumpStackTrace(const unsigned __int64 *, int, void (*)(const char *, void *), void *) const;
    int getStackTrace(unsigned __int64 *, int, int);
    void refreshSymbols();
    void getModuleInfo(void (*)(const char *, void *), void *) const;
    static void *getImplementation();
    static void replaceImplementation(void *);
    static void setNeedsSymInitialize(bool);
};
