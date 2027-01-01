#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkRelocationInfo;
struct hkContainerHeapAllocator;
template <class T, class U> class hkStorageStringMap;
namespace hkTrait { template <int T> struct TraitBool; }

class hkRelocationInfo {
public:
    struct Local {
        char operator==(const hkTrait::TraitBool<1> &) const;
        Local(int, int);
    private:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    public:
        int m_fromOffset;  // 0x0
        int m_toOffset;  // 0x4
    };
    struct Global {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Global(int, void *, const hkClass *, unsigned int);
        int m_fromOffset;  // 0x0
        void * m_toAddress;  // 0x8
        const hkClass * m_toClass;  // 0x10
        unsigned int m_related;  // 0x18
    };
    struct Finish {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Finish(int, const char *);
        int m_fromOffset;  // 0x0
        const char * m_className;  // 0x8
    };
    struct Import {
        char operator==(const hkTrait::TraitBool<1> &) const;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Import(int, const char *);
        int m_fromOffset;  // 0x0
        const char * m_identifier;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkRelocationInfo(const hkRelocationInfo &);
    hkRelocationInfo();
    ~hkRelocationInfo();
    void addLocal(int, int);
    void addGlobal(int, void *, const hkClass *, unsigned int);
    void addFinish(int, const char *);
    void addImport(int, const char *);
    void applyLocalAndGlobal(void *);
    void clear();
    hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator> m_local;  // 0x0
    hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator> m_global;  // 0x10
    hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator> m_finish;  // 0x20
    hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator> m_imports;  // 0x30
    hkStorageStringMap<int, hkContainerHeapAllocator> * m_pool;  // 0x40
};
