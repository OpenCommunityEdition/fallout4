#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkResource : public hkReferencedObject {
public:
    struct Export {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        void * data;  // 0x8
    };
    struct Import {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * name;  // 0x0
        void ** location;  // 0x8
    };
    virtual const char * getName() const = 0;
    virtual void callDestructors();
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator> &, hkArray<hkResource::Export, hkContainerHeapAllocator> &) const = 0;
    virtual void * getContentsPointer(const char *, const hkTypeInfoRegistry *) const = 0;
    virtual const char * getContentsTypeName() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkResource();
};
