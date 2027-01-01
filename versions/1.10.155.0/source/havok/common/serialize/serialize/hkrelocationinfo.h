#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkRelocationInfo;
struct hkContainerHeapAllocator;
template <class V, class Allocator> class hkStorageStringMap;

class hkRelocationInfo {
public:
    struct Local {
        HK_DECLARE_POD_TYPE();
        Local(int from, int to) : m_fromOffset(from), m_toOffset(to) {}
    private:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Local);
    public:
        int m_fromOffset;
        int m_toOffset;
    };
    struct Global {
        HK_DECLARE_POD_TYPE();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Global);
        Global(int from, void *to, const hkClass *klass, unsigned int related) : m_fromOffset(from), m_toAddress(to), m_toClass(klass), m_related(related) {

        }

        int m_fromOffset;
        void *m_toAddress;
        const hkClass *m_toClass;
        unsigned int m_related;
    };
    struct Finish {
        HK_DECLARE_POD_TYPE();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Finish);
        Finish(int from, const char *name) : m_fromOffset(from), m_className(name) {}
        int m_fromOffset;
        const char *m_className;
    };
    struct Import {
        HK_DECLARE_POD_TYPE();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Import);
        Import(int from, const char *name) : m_fromOffset(from), m_identifier(name) {}
        int m_fromOffset;
        const char *m_identifier;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRelocationInfo);
    hkRelocationInfo(const hkRelocationInfo &);
    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();
    void addLocal(int from, int to) { m_local.pushBack(Local(from, to)); }
    void addGlobal(int from, void *to, const hkClass *klass, unsigned int related) { m_global.pushBack(Global(from, to, klass, related)); }
    void addFinish(int from, const char *name) { m_finish.pushBack(Finish(from, name)); }
    void addImport(int, const char *);
    void applyLocalAndGlobal(void *);
    void clear();
    hkArray<Local, hkContainerHeapAllocator> m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator> *m_pool;
};
