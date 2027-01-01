#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkTypeInfoRegistry;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkResource : public hkReferencedObject {
public:
    struct Export {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Export);
        const char *name;
        void *data;
    };
    struct Import {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Import);
        const char *name;
        void **location;
    };
    virtual const char *getName() const = 0;
    virtual void callDestructors();
    virtual void getImportsExports(hkArray<Import, hkContainerHeapAllocator> &, hkArray<Export, hkContainerHeapAllocator> &) const = 0;
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const = 0;
    virtual const char *getContentsTypeName() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkResource);
    virtual ~hkResource();
};
